// ConsoleApplication1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <clocale>
#include <Windows.h>

#pragma comment(lib, "gdiplus.lib")

#include "graphics.h"

Grfx::Graphics g;

struct Point2D {
    int x;
    int y;
};


// БАЗОВЫЙ КЛАСС (ИЕРАРХИЯ ОБЪЕКТОВ)

class GraphicObject {
protected:
    int x, y;
    int colorCode;
    bool isVisible;
    std::vector<Point2D> trajectory;
    size_t currentTrajectoryIndex;

public:
    GraphicObject(int x = 100, int y = 100, int color = 4)
        : x(x), y(y), colorCode(color), isVisible(true), currentTrajectoryIndex(0) {}

    virtual ~GraphicObject() = default;

    virtual GraphicObject* clone() const = 0;
    virtual void draw() const = 0;
    virtual void changeSize(double factor) = 0;

    void setVisibility(bool visible) { isVisible = visible; }
    bool getVisibility() const { return isVisible; }

    void changeColor(int newColor) { colorCode = newColor; }

    void move(int dx, int dy) {
        x += dx;
        y += dy;
    }

    void setTrajectory(const std::vector<Point2D>& points) {
        trajectory = points;
        currentTrajectoryIndex = 0;
    }

    void moveOnTrajectory() {
        if (trajectory.empty()) return;
        x = trajectory[currentTrajectoryIndex].x;
        y = trajectory[currentTrajectoryIndex].y;
        currentTrajectoryIndex = (currentTrajectoryIndex + 1) % trajectory.size();
    }

    virtual void save(std::ostream& os) const {
        os << x << " " << y << " " << colorCode << " " << isVisible << " ";
    }

    virtual void load(std::istream& is) {
        is >> x >> y >> colorCode >> isVisible;
    }
};

// --- КЛАСС КРУГ ---
class MyCircle : public GraphicObject {
private:
    int radius;
public:
    MyCircle(int x = 150, int y = 150, int r = 40, int col = 4)
        : GraphicObject(x, y, col), radius(r) {}

    GraphicObject* clone() const override { return new MyCircle(*this); }

    void draw() const override {
        if (!isVisible) return;
        g.setcolor(colorCode);
        g.circle(x, y, radius);  
    }

    void changeSize(double factor) override { radius = (int)(radius * factor); }

    void save(std::ostream& os) const override {
        os << "Circle ";
        GraphicObject::save(os);
        os << radius << "\n";
    }
    void load(std::istream& is) override {
        GraphicObject::load(is);
        is >> radius;
    }
};

// --- КЛАСС ПРЯМОУГОЛЬНИК ---
class UserRectangle : public GraphicObject {
private:
    int width, height;
public:
   
    UserRectangle(int x = 200, int y = 200, int w = 80, int h = 50, int col = 1)
        : GraphicObject(x, y, col), width(w), height(h) {}

    GraphicObject* clone() const override { return new UserRectangle(*this); }

    void draw() const override {
        if (!isVisible) return;
        g.setcolor(colorCode);
        g.rectangle(x, y, x + width, y + height); 
    }

    void changeSize(double factor) override {
        width = (int)(width * factor);
        height = (int)(height * factor);
    }

    void save(std::ostream& os) const override {
        os << "Rectangle ";
        GraphicObject::save(os);
        os << width << " " << height << "\n";
    }
    void load(std::istream& is) override {
        GraphicObject::load(is);
        is >> width >> height;
    }
};

// --- КЛАСС АГРЕГАТ (КОМПОНОВЩИК) ---
class Aggregate : public GraphicObject {
private:
    std::vector<GraphicObject*> elements;
public:
    Aggregate() : GraphicObject(0, 0, 0) {}
    ~Aggregate() { for (auto el : elements) delete el; }

    Aggregate(const Aggregate& other) : GraphicObject(other) {
        for (auto el : other.elements) this->elements.push_back(el->clone());
    }

    GraphicObject* clone() const override { return new Aggregate(*this); }

    void add(const GraphicObject* obj) {
        elements.push_back(obj->clone()); 
    }

    void draw() const override {
        if (!isVisible) return;
        for (auto el : elements) el->draw();
    }

    void changeSize(double factor) override {
        for (auto el : elements) el->changeSize(factor);
    }

    void save(std::ostream& os) const override {
        os << "Aggregate " << elements.size() << " " << isVisible << "\n";
        for (auto el : elements) el->save(os);
    }
    void load(std::istream&) override {}
};

// СЕРВИСНЫЕ ФУНКЦИИ ПРОГРАММЫ

void redrawAll(const std::vector<GraphicObject*>& objects) {
    g.cls(); // Очистка графического окна
    for (auto obj : objects) {
        obj->draw();
    }
}

void printHelp() {
    std::cout << "\n======= DOVIDKA KOMAND (F1) =======\n"
        << "h - Pokazaty dovidku\n"
        << "1 - Stvoryty Kolo\n"
        << "2 - Stvoryty Priamokutnyk\n"
        << "3 - Peremaliuvaty ekran\n"
        << "4 - Vybraty obiekt za indeksom\n"
        << "5 - Menu dii (Traiektoriia, kolir, rozmir)\n"
        << "6 - Zbyraty Ahrehat\n"
        << "7 - Zberehty u fail\n"
        << "8 - Zavantazhyty z failu\n"
        << "0 - Vykhid\n"
        << "==================================\n";
}

int main() {
    std::vector<GraphicObject*> objects;
    int activeIndex = -1;
    std::string command;

    printHelp();

    while (true) {
        std::cout << "\nVvedit komandu (h - dovidka): ";
        std::cin >> command;

        if (command == "0") {
            break;
        }
        if (command == "h") {
            printHelp();
            continue;
        }

        if (command == "1") {
            int x, y, r, col;
            std::cout << "Vvedit x, y, radius, kolir (napryklad: 150 150 40 4): ";
            std::cin >> x >> y >> r >> col;
            objects.push_back(new MyCircle(x, y, r, col));
            redrawAll(objects);
            activeIndex = objects.size() - 1;
            std::cout << "Kolo stvoreno. Indeks obiekta: " << activeIndex << "\n";
        }
        else if (command == "2") {
            int x, y, w, h, col;
            std::cout << "Vvedit x, y, shyrynu, vysotu, kolir: ";
            std::cin >> x >> y >> w >> h >> col;
            objects.push_back(new UserRectangle(x, y, w, h, col));
            redrawAll(objects);
            activeIndex = objects.size() - 1;
            std::cout << "Priamokutnyk stvoreno. Indeks obiekta: " << activeIndex << "\n";
        }
        else if (command == "3") {
            redrawAll(objects);
            std::cout << "Ekran onovleno. Obiektiv: " << objects.size() << "\n";
        }
        else if (command == "4") {
            if (objects.empty()) {
                std::cout << "Spysok obiektiv porozhnii.\n";
                continue;
            }
            std::cout << "Vvedit indeks obiekta (0 - " << objects.size() - 1 << "): ";
            std::cin >> activeIndex;
            if (activeIndex >= 0 && activeIndex < (int)objects.size()) {
                std::cout << "Obiekt " << activeIndex << " teper aktyvnii.\n";
            }
            else {
                activeIndex = -1;
                std::cout << "Nekorektnii indeks.\n";
            }
        }
        else if (command == "5") {
            if (activeIndex == -1 || activeIndex >= (int)objects.size()) {
                std::cout << "Spochatku vyberit obiekt komandoi 4!\n";
                continue;
            }
            GraphicObject* active = objects[activeIndex];
            std::cout << "Oberyt diiu (a-traiektoriia, b-kolir, c-rozmir, d-vydymist): ";
            char act; std::cin >> act;

            if (act == 'a') {
                std::vector<Point2D> traj = { {150, 150}, {250, 150}, {250, 250}, {150, 250} };
                active->setTrajectory(traj);
                active->moveOnTrajectory();
                std::cout << "Obiekt zmistyvsiia.\n";
            }
            else if (act == 'b') {
                int c; std::cout << "Novii kolir (chislo): "; std::cin >> c;
                active->changeColor(c);
            }
            else if (act == 'c') {
                double f; std::cout << "Koeficient deformacii: "; std::cin >> f;
                active->changeSize(f);
            }
            else if (act == 'd') {
                active->setVisibility(!active->getVisibility());
                std::cout << "Stan vydymosti zmineno.\n";
            }
            redrawAll(objects);
        }
        else if (command == "6") {
            if (objects.empty()) {
                std::cout << "Nemaie fihur dlia obednannia.\n";
                continue;
            }
            Aggregate* agg = new Aggregate();
            for (auto obj : objects) {
                agg->add(obj);
            }
            objects.push_back(agg);
            std::cout << "Ahrehat stvoreno.\n";
            redrawAll(objects);
            activeIndex = objects.size() - 1;
        }
        else if (command == "7") {
            std::string filename;
            std::cout << "Vvedit nazvu failu dlia zberezhennia: ";
            std::cin >> filename;
            std::ofstream out(filename);
            if (!out) {
                std::cout << "Pomylka vidkryttiia failu!\n";
                continue;
            }
            out << objects.size() << "\n";
            for (auto obj : objects) {
                obj->save(out);
            }
            std::cout << "Zberezheno v " << filename << "\n";
        }
        else if (command == "8") {
            std::string filename;
            std::cout << "Vvedit nazvu failu dlia zavantazhennia: ";
            std::cin >> filename;
            std::ifstream in(filename);
            if (!in) {
                std::cout << "Fail ne znaideno!\n";
                continue;
            }
            for (auto obj : objects) {
                delete obj;
            }
            objects.clear();
            size_t count;
            in >> count;
            for (size_t i = 0; i < count; ++i) {
                std::string type;
                in >> type;
                GraphicObject* obj = nullptr;
                if (type == "Circle") {
                    obj = new MyCircle();
                    obj->load(in);
                }
                else if (type == "Rectangle") {
                    obj = new UserRectangle();
                    obj->load(in);
                }
                if (obj) {
                    objects.push_back(obj);
                }
            }
            redrawAll(objects);
            activeIndex = objects.empty() ? -1 : 0;
            std::cout << "Uspishno zavantazheno.\n";
        }
    }

    for (auto obj : objects) {
        delete obj;
    }
    return 0;
}