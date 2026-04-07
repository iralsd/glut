#include <iostream>
#include <vector>
#define _USE_MATH_DEFINES // математические всякие переменные 
#include "glut.h" 
#include <math.h>
#include <cassert>//для упрощения процесса откладки
using namespace std;

//сравнение , равноесть
bool equal(double first, double second) {
    return abs(first - second) < 0.001;
}
//перевод в радианы
double deg_to_rad(double angle) {
    return (angle / 180) * M_PI;
}

double rad_to_deg(double angle) {
    return (angle / M_PI) * 180;
}

//классы фигур
class Line;

struct Point {
    double x;
    double y;

    Point() : x(0.), y(0.) {}

    Point(double x, double y) : x(x), y(y) {}

    Point(Point first, Point second) {
        x = first.x + second.x;
        x /= 2;
        y = first.y + second.y;
        y /= 2;
    }
    //поворот на угол (в градусах, против часовой стрелки) относительно точки;
    void rotate(const Point& center, double rad) {
        double x_2 = center.x + cos(rad) * (x - center.x) - sin(rad) * (y - center.y);
        double y_2 = center.y + sin(rad) * (x - center.x) + cos(rad) * (y - center.y);
        x = x_2;
        y = y_2;
    }
    //гомотетию с коэффициентом coefficient и центром center.
    /*Гомотетия есть преобразование подобия. Гомотетия имеет центр и коэффициент.
    Они так и называются "центр гомотетии" и "коэффициент гомотетии". Центр гомотетии может находится где угодно
    В результате получается фигура, подобная исходной, но площадь ее в k² больше.
    При k > 1 получаемая подобная фигура по площади больше исходной.
    При 0 < k < 1 получаемая подобная фигура по площади меньше исходной.*/
    void scale(const Point& center, double coe) {
        x = (x - center.x) * coe + center.x;
        y = (y - center.y) * coe + center.y;
    }
    //симетрии относительно
    void reflect(const Point& center) {
        scale(center, -1);
    }

    void reflect(const Line&);

    void drawPoint() {
        // Установка толщины линии
        glPointSize(3);
        glBegin(GL_POINTS);
        glColor3f(0.0, 0.0, 0.0); // Белый цвет
        glVertex2f(x, y);
        glEnd();
    }
};



double dist(const Point& first, const Point& second) {
    return sqrt(pow((first.x - second.x), 2) + pow((first.y - second.y), 2));
}
//вектор умножения
double vecMultiply(const Point& first, const Point& second) {
    return first.x * second.y - first.y * second.x;
}

bool between(const Point& first, const Point& second, const Point target) {
    return (min(first.x, second.x) <= target.x) && (max(first.x, second.x) >= target.x) &&
        (min(first.y, second.y) <= target.y) && (max(first.y, second.y) >= target.y);
}
//операторы точки
double operator*(const Point first, const Point second) {
    return first.x * second.x + first.y * second.y;
}

Point operator+(const Point first, const Point second) {
    return { first.x + second.x, first.y + second.y };
}

Point operator-(const Point first, const Point second) {
    return { first.x - second.x, first.y - second.y };
}

bool operator==(const Point& first, const Point& second) {
    return equal(first.x, second.x) && equal(first.y, second.y);
}

bool operator!=(const Point& first, const Point& second) { return !(first == second); }


class Line {
public:
    double a_;
    double b_;
    double c_;

private:
    void normalise() {
        //сравниваем не равны ли
        if (!equal(b_, 1.) && !equal(b_, 0.)) {
            a_ /= b_;
            c_ /= b_;
            b_ = 1.;
        }
    }

    Line(double a, double b, double c) : a_(a), b_(b), c_(c) {
        normalise();
    };

public:
    Line(const Point& first, const Point& second) {
        a_ = first.y - second.y;
        b_ = second.x - first.x;
        c_ = first.x * second.y - second.x * first.y;
        normalise();
    }

    Line(double k, double b) {
        a_ = -k;
        b_ = 1;
        c_ = -b;
    }

    Line(const Point& point, double k) : a_(-k), b_(1) {
        c_ = point.x * k - point.y;
    }

    void draw() {
        // Установка цвета линии
        glColor3f(0.0, 0.0, 0.0); // черный цвет

        // Вычисление точек начала и конца линии
        float x1, y1, x2, y2;

        // Проверка на вертикальную линию
        if (a_ == 0.0f) {
            // Вертикальная линия: x = c
            x1 = c_;
            y1 = -1000.0f; // Пример минимальной y
            x2 = c_;
            y2 = 1000.0f; // Пример максимальной y
        }
        else {
            // Не вертикальная линия: y = (-b/a)x + c/a
            double k = -a_ / b_;
            double b = -c_ / b_;
            x1 = -1000; x2 = 1000;
            y1 = x1 * k + b;
            y2 = x2 * k + b;
        }

        // Начало рисования
        glBegin(GL_LINES);
        glLineWidth(2);
        // Рисование линии
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);

        // Завершение рисования
        glEnd();
    }
};

bool operator==(const Line& first, const Line& second) {
    return equal(first.a_, second.a_) &&
        equal(first.b_, second.b_) &&
        equal(first.c_, second.c_);
}

bool operator!=(const Line& first, const Line& second) {
    return !(first == second);
}
//ортогональность
Line orthogonal(const Line line, const Point axis = { 0, 0 }) {
    Point n_1 = Point(axis.x, axis.y);
    Point n_2 = Point(axis.x + line.a_, axis.y + line.b_);
    return { n_1, n_2 };
}

int type(const Line& first, const Line& second) {
    if (equal(first.b_, 0)) {
        if (equal(second.b_, 0)) {
            if (equal(first.a_ / first.c_, second.a_ / second.c_)) {
                return 0;
            }
            else {
                return -1;
            }
        }
        else {
            return 1;
        }
    }
    else {
        if (equal(second.b_, 0)) {
            return 1;
        }
        else {
            if (equal(first.a_ / first.b_, second.a_ / second.b_)) {
                if (equal(first.c_ / first.b_, second.c_ / second.b_)) {
                    return 0;
                }
                else {
                    return -1;
                }
            }
        }
    }
    return 1;
}
//ищем пересечение
Point intersect(const Line& first, const Line& second) {
    assert(!equal(first.a_ * second.b_ - second.a_ * first.b_, 0));
    /*Assert — это специальная конструкция, позволяющая проверять предположения о значениях произвольных данных в произвольном месте программы.
    Эта конструкция может автоматически сигнализировать при обнаружении некорректных данных,
    что обычно приводит к аварийному завершению программы с указанием места обнаружения некорректных данных*/
    double x = (first.b_ * second.c_ - second.b_ * first.c_) /
        (first.a_ * second.b_ - second.a_ * first.b_);
    double y = (first.c_ * second.a_ - second.c_ * first.a_) /
        (first.a_ * second.b_ - second.a_ * first.b_);
    return { x, y };
}

//отражение ищем ортогональ и пересечение
void Point::reflect(const Line& line) {
    Line ort = orthogonal(line, *this);
    Point inter = intersect(line, ort);
    reflect(inter);
}

//абстрактный класс фигуры
class Shape {
public:
    /*Виртуальные функции — специальный вид методов класса. Виртуальная функция отличается об обычной функции тем,
    что для обычной функции связывание вызова функции с ее определением осуществляется на этапе компиляции. Для виртуальных функций это происходит во время выполнения программы.

    Для объявления виртуальной функции используется ключевое слово virtual. Метод класса может быть объявлен как виртуальный, если
    класс, содержащий виртуальный метод (виртуальную функцию), базовый в иерархии порождения;
    реализация функции зависит от класса и будет различной в каждом порожденном классе.*/
    virtual void draw() const = 0;
    virtual double perimeter() = 0;

    virtual double area() const = 0;

    virtual bool operator==(const Shape& another) const = 0;

    bool operator!=(const Shape& another) const {
        return !(*this == another);
    }
    //равна ли фигура в геом смысле
    virtual bool isCongruentTo(const Shape& another) const = 0;
    //подобна ли фигура другой
    virtual bool isSimilarTo(const Shape& another) const = 0;
    //находится ли точка внутри
    virtual bool containsPoint(const Point& point) const = 0;
    //поворот на угол
    virtual void rotate(const Point& center, double angle) = 0;
    //симетрия
    virtual void reflect(const Point& center) = 0;
    virtual void reflect(const Line& axis) = 0;
    //гомотетия
    virtual void scale(const Point& center, double coefficient) = 0;

    virtual ~Shape() = default;
};

class Polygon : public Shape {
protected:
    vector<Point> vertices_;

    Point vert(int pos) const {
        int ver = verticesCount();
        return vertices_[((pos % ver) + ver) % ver];
    }

public:
    void print() const {
        for (int i = 0; i < verticesCount(); i++) {
            std::cout << '{' << vert(i).x << ", " << vert(i).y << "}, ";
        }
        std::cout << '\n';
    }
    //количество вершин
    int verticesCount() const {
        return vertices_.size();
    }
    //АААААААА ВЕКТОРА
    vector<Point> getVertices() const {
        vector <Point> ver = vertices_;
        return ver;
    }

    bool isConvex() const {
        bool flag = true;
        for (int i = 0; i < verticesCount(); i++) {
            Point p_1 = vert(i) - vert(i + 1);
            Point p_2 = vert(i + 2) - vert(i + 1);
            if (vecMultiply(p_1, p_2) < 0) {
                flag = false;
                break;
            }
        }
        if (flag) {
            return true;
        }
        flag = true;
        for (int i = 0; i < verticesCount(); i++) {
            Point p_1 = vert(i) - vert(i + 1);
            Point p_2 = vert(i + 2) - vert(i + 1);
            if (vecMultiply(p_2, p_1) < 0) {
                flag = false;
            }
        }
        if (flag) {
            return true;
        }
        return false;
    }

    Polygon(const vector<Point>& ver) : vertices_(ver) {}

    template<typename... T>
    Polygon(T... points) : vertices_({ points... }) {};
    //периметр(Модификатор override может использоваться с любым методом, который должен быть переопределением)
    double perimeter() override {
        if (vertices_.size() <= 1) {
            return 0;
        }
        double su = 0;
        for (int i = 0; i < verticesCount(); i++) {
            su += dist(vert(i - 1), vert(i));
        }
        return su;
    }

    double area() const override {
        double su = 0;
        int count = verticesCount();
        for (int i = 0; i < count; i++) {
            su += vertices_[i].x * vertices_[(i + 1) % count].y -
                vertices_[i].y * vertices_[(i + 1) % count].x;
        }
        return fabsl(su / 2);
    }

    bool operator==(const Shape& another) const override {
        auto casted = dynamic_cast<const Polygon*>(&another);
        if (casted == nullptr || casted->verticesCount() != verticesCount()) {
            return false;
        }
        else {
            bool flag;
            int count = verticesCount();
            for (int k = -1; k < 2; k += 2) {
                for (int i = 0; i < count; i++) {
                    flag = true;
                    for (int j = 0; j < count; j++) {
                        if (vert(j) != casted->vert((i + j) * k)) {
                            flag = false;
                            break;
                        }
                    }
                    if (flag) {
                        return true;
                    }
                }
            }
            return false;
        }
    }
    bool isCongruentTo(const Shape& another) const override {
        bool f_1 = isSimilarTo(another);
        bool f_2 = equal(another.area(), area());
        bool flag = f_1 && f_2;
        return flag;
    }

    bool isSimilarTo(const Shape& another) const override {
        auto casted = dynamic_cast<const Polygon*>(&another);//адрес родителя потомка к адресу потомка
        if (casted == nullptr || casted->verticesCount() != verticesCount()) { // проверяем одинаковое ли количество вершин
            return false;
        }
        bool flag = false;
        int count = verticesCount();// присваиваем каунту количество вершин
        for (int k = 1; k > -2; k -= 2) {
            for (int i = 0; i < count; i++) {
                flag = true;
                double coe = dist(casted->vert((i + 1) * k), casted->vert(i * k));//растояние углов соседних
                coe /= dist(vert(1), vert(0));
                for (int j = 0; j < count; j++) {
                    Point v1 = vert(j) - vert(j + 1);//точка между точками
                    Point v2 = vert(j + 2) - vert(j + 1);
                    double v_cos = (v1 * v2) / sqrt(v1.x * v1.x + v1.y * v1.y) /
                        sqrt(v2.x * v2.x + v2.y * v2.y);// ищем косинус между вертикалями 
                    Point w1 = casted->vert((i + j) * k) - casted->vert((i + j + 1) * k);
                    Point w2 = casted->vert((i + j + 2) * k) - casted->vert((i + j + 1) * k);
                    double w_cos = (w1 * w2) / sqrt(w1.x * w1.x + w1.y * w1.y) /
                        sqrt(w2.x * w2.x + w2.y * w2.y);
                    if (!(equal(dist(casted->vert((i + j) * k),// если растояние между вертекалямии не равны 
                        casted->vert((i + j + 1) * k)),
                        coe * dist(vert(j), vert(j + 1))) &&
                        equal(v_cos, w_cos))) {// косинусы вертикалями равны  
                        flag = false;
                        break;
                    }
                }
                if (flag) {
                    return true;
                }
            }
        }
        return false;
    }

    bool containsPoint(const Point& point) const override {
        if (verticesCount() <= 2) {
            return false;
        }
        int count = verticesCount();
        int amount = 0;
        Line line = Line(point, point + Point(1, 1));
        for (int i = 0; i < count; i++) {
            auto& cur = vertices_[i];
            auto next = vert(i + 1);
            if (equal(cur.x * line.a_ + cur.y * line.b_ + line.c_, 0)) {
                if (equal(next.x * line.a_ + next.y * line.b_ + line.c_, 0)) {
                    if (between(cur, next, point)) {
                        return true;
                    }
                    if (point.x <= cur.x) {
                        amount++;
                        i++;
                    }
                    continue;
                }
                auto prev = vert(i - 1);
                if (cur.x < point.x) {
                    continue;
                }
                if (equal(cur.x, point.x)) {
                    return true;
                }
                if ((next.x * line.a_ + next.y * line.b_ + line.c_ > 0 &&
                    prev.x * line.a_ + prev.y * line.b_ + line.c_ < 0) ||
                    (next.x * line.a_ + next.y * line.b_ + line.c_ < 0 &&
                        prev.x * line.a_ + prev.y * line.b_ + line.c_ > 0)) {
                    amount++;
                }
                else {
                    continue;
                }
            }
            else {
                if (type(line, Line(cur, next)) > 0) {
                    Point cross = intersect(line, Line(cur, next));
                    if (cross.x >= point.x &&
                        between(cur, next, cross) && cross != cur && cross != next) {
                        amount++;
                    }
                }
            }
        }
        return (amount % 2 == 1);
    }

    void rotate(const Point& center, double angle) override {
        double rad = deg_to_rad(angle);
        for (int i = 0; i < verticesCount(); ++i) {
            vertices_[i].rotate(center, rad);
        }
    }

    void reflect(const Point& center) override {
        for (int i = 0; i < verticesCount(); ++i) {
            vertices_[i].reflect(center);
        }
    }

    void reflect(const Line& axis) override {
        for (int i = 0; i < verticesCount(); ++i) {
            vertices_[i].reflect(axis);
        }
    }

    void scale(const Point& center, double coefficient) override {
        for (int i = 0; i < verticesCount(); ++i) {
            vertices_[i].scale(center, coefficient);
        }
    }

    void draw() const override {
        if (vertices_.size() < 3) {
            return; // невозможно нарисовать многоугольник с менее чем 3 вершинами
        }
        // установка цвета многоугольника

        // начало рисования
        glBegin(GL_LINE_LOOP);

        // рисование каждой вершины
        for (const Point& vertex : vertices_) {
            glVertex2f(vertex.x, vertex.y);
        }

        // завершение рисования
        glEnd();
    }
};


class Ellipse : public Shape {
    Point first_;
    Point second_;

protected:
    double distance_;

    vector<double> abc() const {
        double a = distance_ / 2;
        double b = sqrt(pow(a, 2) - pow(dist(first_, second_) / 2, 2));
        double c = sqrt(pow(a, 2) - pow(b, 2));
        if (a < b) { swap(a, b); }
        return { a, b, c };
    }

public:
    pair<Point, Point> focuses() const {
        return make_pair(first_, second_);
    }

    pair<Line, Line> directrices() const {
        auto params = abc();
        Line line = Line(first_, second_);
        Point d_1 = first_;
        d_1.scale(second_, (params[0] + params[0] * params[0] / params[2]) / (2 * params[0]));
        Point d_2 = second_;
        d_2.scale(first_, (params[0] + params[0] * params[0] / params[2]) / (2 * params[0]));
        return { Line(d_1, d_1 + Point(line.a_, line.b_)),
                Line(d_2, d_2 + Point(line.a_, line.b_)) };
    }
    //эксцентриситет
    double eccentricity() const {
        auto params = abc();
        return params[2] / params[0];
    }

    Point center() const {
        return { (first_.x + second_.x) / 2, (first_.y + second_.y) / 2 };
    }

    Ellipse(Point first, Point second, double distance) :
        first_(first), second_(second), distance_(distance) {}

    double perimeter() override {
        auto params = abc();
        return M_PI * (3 * (params[0] + params[1]) -
            sqrtl((3 * params[0] + params[1]) * (params[0] + 3 * params[1])));
    }

    double area() const override {
        auto params = abc();
        return M_PI * params[0] * params[1];
    }

    bool operator==(const Shape& another) const override {
        auto casted = dynamic_cast<const Ellipse*>(&another);
        if ((casted != nullptr) &&
            ((casted->first_ == first_ && casted->second_ == second_) ||
                (casted->first_ == second_ && casted->second_ == first_)) &&
            equal(casted->distance_, distance_)) {
            return true;
        }
        return false;
    }
    //соответствие геом смысл
    bool isCongruentTo(const Shape& another) const override {
        auto casted = dynamic_cast<const Ellipse*>(&another);
        if ((casted != nullptr) &&
            equal(dist(casted->first_, casted->second_),
                dist(first_, second_)) &&
            equal(casted->distance_, distance_)) {
            return true;
        }
        return false;
    }
    //подобность
    bool isSimilarTo(const Shape& another) const override {
        auto casted = dynamic_cast<const Ellipse*>(&another);
        if ((casted != nullptr) &&
            equal(dist(casted->first_, casted->second_),
                dist(first_, second_) * casted->distance_ / distance_)) {
            return true;
        }
        return false;
    }

    bool containsPoint(const Point& point) const override {
        if (dist(point, first_) + dist(point, second_) <= distance_) {
            return true;
        }
        return false;
    }
    //поворот на угол
    void rotate(const Point& center, double angle) override {
        double rad = deg_to_rad(angle);
        first_.rotate(center, rad);
        second_.rotate(center, rad);
    }

    void reflect(const Point& center) override {
        first_.reflect(center);
        second_.reflect(center);
    }

    void reflect(const Line& axis) override {
        first_.reflect(axis);
        second_.reflect(axis);
    }

    void scale(const Point& center, double coefficient) override {
        first_.scale(center, coefficient);
        second_.scale(center, coefficient);
        distance_ *= coefficient;
    }

    void draw() const override
    {
        const auto params = abc();
        const double a = params[0];
        const double b = params[1];
        Point center((first_.x + second_.x) / 2, (first_.y + second_.y) / 2);
        Point rotat(first_.x - second_.x, first_.y - second_.y);
        double degree = atan(rotat.y / rotat.x);

        const int N = 360; // количество точек для разбиения круга
        glLineWidth(2);
        glBegin(GL_LINE_LOOP); // начинаем рисование линейного контура
        for (int i = 0; i < N; i++) // итерируемся по углам
        {
            double angle = deg_to_rad(i);
            double x = a * cos(angle) + center.x; // рассчитываем координату x
            double y = b * sin(angle) + center.y; // рассчитываем координату y
            Point rotated(x, y);
            rotated.rotate(center, degree);
            glVertex2f(rotated.x, rotated.y); // добавляем точку к контуру
        }
        glEnd(); // завершаем рисование
    }
};

// круг частный случай элипса
class Circle : public Ellipse {
public:
    pair<Line, Line> directrices() const = delete;

    double eccentricity() const { return 0; }

    double radius() const {
        return distance_ / 2;
    }

    Circle(Point point, double radius) : Ellipse(point, point, radius * 2) {}

    void draw() const override
    {
        const int N = 360;
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < N; i++)
        {
            double angle = deg_to_rad(i);
            double x = radius() * cos(angle) + center().x;
            double y = radius() * sin(angle) + center().y;
            glVertex2f(x, y);
        }
        glEnd();

    }
};

// прямоугольник частный случай многоугольника
class Rectangle : public Polygon {
public:
    Point center() const {
        vector<Point> ver = getVertices();
        return { (ver[0].x + ver[2].x) / 2, (ver[0].y + ver[2].y) / 2 };
    }

    std::pair<Line, Line> diagonals() const {
        vector<Point> ver = getVertices();
        return { Line(ver[0], ver[2]), Line(ver[1], ver[3]) };
    }

    Rectangle(Point first, Point second, double k) :
        Polygon(first, Point(0, 0), second, Point(0, 0)) {
        double angle = M_PI - 2 * atan(k);
        Point middle = Point(first, second);
        first.rotate(middle, angle);
        vertices_[1] = first;
        second.rotate(middle, angle);
        vertices_[3] = second;
    }

    Rectangle(Point first, Point second) :
        Polygon(first, Point(0, 0), second, Point(0, 0)) {
        vertices_[0] = first;
        vertices_[1] = Point(first.x, second.y);
        vertices_[2] = second;
        vertices_[3] = Point(second.x, first.y);
    }
};

// квадрат частный случай многоугольника
class Square : public Rectangle {
public:
    //типа очертание круга
    Circle circumscribedCircle() const {
        vector<Point> ver = getVertices();
        return { center(), dist(ver[0], ver[1]) / 2 };
    }

    Circle inscribedCircle() const {
        vector<Point> ver = getVertices();
        return { center(), dist(ver[0], ver[2]) / 2 };
    }

    Square(Point first, Point second) : Rectangle(first, second, 1) {}
};

//треугольник частный случай многоугольника

class Triangle : public Polygon {
    using Polygon::Polygon;

public:
    Circle circumscribedCircle() const {
        Line first = orthogonal(Line(vertices_[0], vertices_[1]),
            Point((vertices_[0].x + vertices_[1].x) / 2,
                (vertices_[0].y + vertices_[1].y) / 2));
        Line second = orthogonal(Line(vertices_[1], vertices_[2]),
            Point((vertices_[1].x + vertices_[2].x) / 2,
                (vertices_[1].y + vertices_[2].y) / 2));
        Point center = intersect(first, second);
        return { center, dist(center, vertices_[0]) };
    }

    Circle inscribedCircle() const {
        double a = dist(vertices_[0], vertices_[1]);
        double b = dist(vertices_[1], vertices_[2]);
        double c = dist(vertices_[2], vertices_[0]);
        Point tmp;
        tmp.x = (vertices_[2].x * a + vertices_[0].x * b + vertices_[1].x * c) / (a + b + c);
        tmp.y = (vertices_[2].y * a + vertices_[0].y * b + vertices_[1].y * c) / (a + b + c);
        return { tmp, 2 * area() / (a + b + c) };
    }

    Point centroid() const {
        double x = (vertices_[0].x + vertices_[1].x + vertices_[2].x) / 3;
        double y = (vertices_[0].y + vertices_[1].y + vertices_[2].y) / 3;
        return { x, y };
    }

    Point orthocenter() const {
        Line first = orthogonal(Line(vertices_[0], vertices_[1]), vertices_[2]);
        Line second = orthogonal(Line(vertices_[1], vertices_[2]), vertices_[0]);
        return intersect(first, second);
    }

    Line EulerLine() const {
        return { circumscribedCircle().center(), orthocenter() };
    }

    Circle ninePointsCircle() const {
        Point first = circumscribedCircle().center();
        Point second = orthocenter();
        Point center = Point((first.x + second.x) / 2, (first.y + second.y) / 2);
        return { center, circumscribedCircle().radius() / 2 };
    }
};

// прототипы глобальных функций
void RenderScene(void);								//вызывается при перерисовке экрана
void SetupRC(void);									//начальные установки
void ChangeSize(int, int);							//вызывается при изменении размеров окна
//	void TimerFunction(int); //работа с таймером
//void keyboardFunc(unsigned char , int , int );		//обработка клавиатуры
//void SkeyboardFunc(int , int , int );				//обработка клавиатуры - функциональные клавиши
//void Mouse(int button, int state, int x, int y);	//обработка мыши
// Глобальные переменные:


// текущие ширина и высота клиентской области окна приложения
int size = 10;
int iter = 0;
GLfloat windowWidth = 10;
GLfloat windowHeight = 10;


/* функция отображает линию */
void DrawLine(float x1, float y1, float x2, float y2) {
    glBegin(GL_LINES);
    glColor3f(0.0, 0.0, 0.0);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);

    glEnd();
}


void DrawOs() {

    DrawLine(1000, 0, -1000, 0);
    DrawLine(0, 1000, 0, -1000);
    DrawLine(1000, 0, 950, 30);
    DrawLine(1000, 0, 950, -30);
    DrawLine(0, 1000, -30, 950);
    DrawLine(0, 1000, 30, 950);
    for (int i = -950; i <= 950; i += 50) {
        DrawLine(i, 15, i, -15);
    }
    for (int i = -950; i <= 950; i += 50) {
        DrawLine(15, i, -15, i);
    }
}

//ура прошли геому
class Button {
private:
    double x;
    double y;
    double width;
    double height;
    const char* text;
public:
    Button() : x(0), y(0), width(0), height(0), text(nullptr) {};
    Button(double x, double y, double width, double height, const char* text)
        : x(x), y(y), width(width), height(height), text(text) {};

    vector <double> colors;
    void setColor(double first, double second, double third) {
        colors.push_back(first);
        colors.push_back(second);
        colors.push_back(third);
    }

    void drawButton() {

        //Отрисовка кнопки
        glBegin(GL_POLYGON);
        glColor3f(colors[0], colors[1], colors[2]); // Серый цвет
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glVertex2f(x + width, y + height);
        glVertex2f(x, y + height);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f); // Серый цветw
        int textLength = strlen(text);
        float textX = x + 20;
        float textY = y + 25;

        glRasterPos2f(textX, textY);
        for (int i = 0; i < textLength; i++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
        }
    }
    /// <summary>
    /// 
    /// </summary>
    /// <param name="najatie"></param>
    /// <returns></returns>
    bool isButtonHovered(Point& najatie) {
        return najatie.x >= this->x && najatie.x <= this->x + this->width &&
            najatie.y >= this->y && najatie.y <= this->y + this->height;
    }

};
int editing_number = -1;
vector <Shape*> Shapes;
enum MenuState
{
    MAIN,
    CREATION,
    POLYGON,
    ELLIPSE,
    CIRCLE,
    RECTANGLE,
    SQUARE,
    TRIANGLE,
    EDIT,
    INFO,
    DELETE,
    ISCONGRUENT,
    ISSIMILAR,
    HOMOTHETY,
    ROTATE,
    CONTAINP
};

MenuState currentMenuState = MAIN;
//кнопки меню
Button bPolygon(-900, -900, 200, 75, "Polygon");
Button bEllipse(-650, -900, 200, 75, "Ellipse");
Button bCircle(-400, -900, 200, 75, "Circle");
Button bRectangle(-900, -800, 200, 75, "Rectangle");
Button bTriangle(-650, -800, 200, 75, "Triangle");
Button bSquare(-400, -800, 200, 75, "Square");
Button to_Main_Menu(700, -900, 200, 75, "To start");

Button Delete(200, -900, 200, 75, "Delete");
Button Create(450, -900, 200, 75, "Create");
Button Edit(700, -900, 200, 75, "Edit");
Button Info(-900, -900, 200, 75, "Info");
Button isCongruent(-650, -900, 250, 75, "isCongruent");
Button isSimilar(-350, -900, 200, 75, "isSimilar");
Button Homothety(-650, -800, 250, 75, "Homothety");
Button Rotate(-900, -800, 200, 75, "Rotate");
Button ContainP(-350, -800, 200, 75, "ContainP");
Button Exit(450, -800, 200, 75, "Exit");

void mouseClickHandler(int button, int state, int x, int y) {
    // проверка нажатия левой кнопки мыши
    setlocale(LC_ALL, "rus");
    double X, Y;
    X = (x - 450) * 2, Y = 700 - (y * 2);
    if (X < 0)
    {
        X -= 200;
    }
    Point najatie(X, Y);
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        //cout << x << " " << y << '\n';
        //cout << X << " " << Y << '\n';
        switch (currentMenuState)
        {
        case MAIN:
            // Проверяем, на какую кнопку основного меню был сделан щелчок
            if (Create.isButtonHovered(najatie))
            {
                currentMenuState = CREATION;
                glutPostRedisplay();
            }
            else if (Edit.isButtonHovered(najatie))
            {
                currentMenuState = EDIT;
                glutPostRedisplay();
            }
            else if (Info.isButtonHovered(najatie)) {
                currentMenuState = INFO;
                glutPostRedisplay();
            }
            else if (Delete.isButtonHovered(najatie)) {
                currentMenuState = DELETE;
                glutPostRedisplay();
            }
            else if (isCongruent.isButtonHovered(najatie)) {
                currentMenuState = ISCONGRUENT;
                glutPostRedisplay();
            }
            else if (isSimilar.isButtonHovered(najatie)) {
                currentMenuState = ISSIMILAR;
                glutPostRedisplay();
            }
            else if (Homothety.isButtonHovered(najatie)) {
                currentMenuState = HOMOTHETY;
                glutPostRedisplay();
            }
            else if (Rotate.isButtonHovered(najatie)) {
                currentMenuState = ROTATE;
                glutPostRedisplay();
            }
            else if (ContainP.isButtonHovered(najatie)) {
                currentMenuState = CONTAINP;
                glutPostRedisplay();
            }
            else if (Exit.isButtonHovered(najatie)) {
                exit(0);
                break;
            }

            break;
        case CREATION:
            if (bPolygon.isButtonHovered(najatie))
            {
                currentMenuState = POLYGON;
                glutPostRedisplay();
            }
            if (bRectangle.isButtonHovered(najatie))
            {
                currentMenuState = RECTANGLE;
                glutPostRedisplay();
            }
            if (bSquare.isButtonHovered(najatie))
            {
                currentMenuState = SQUARE;
                glutPostRedisplay();
            }
            if (bEllipse.isButtonHovered(najatie))
            {
                currentMenuState = ELLIPSE;
                glutPostRedisplay();
            }
            if (bCircle.isButtonHovered(najatie))
            {
                currentMenuState = CIRCLE;
                glutPostRedisplay();
            }
            if (bTriangle.isButtonHovered(najatie))
            {
                currentMenuState = TRIANGLE;
                glutPostRedisplay();
            }
            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }

            break;
        case INFO:
            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            if (true) {
                if (Shapes.size() == 0) {
                    cout << "Не о чем выводить информацию, фигур пока что нет." << endl;
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
                else {
                    cout << "Введите номер объекта, о котором выведется информация: от 1 до " << Shapes.size() << endl;
                    int n;
                    cin >> n;
                    n--;
                    cout << "Периметр фигуры = " << Shapes[n]->perimeter() << endl;
                    cout << "Площаадь фигуры = " << Shapes[n]->area() << endl;
                    if (auto casted = dynamic_cast<const Polygon*>(Shapes[n]) != nullptr) {
                        Polygon a = casted;
                        if (a.isConvex()) {
                            cout << "Данный многоугольник выпуклый" << endl;
                        }
                        else {
                            cout << "Данный многоугольник вогнутый" << endl;
                        }
                    }
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
            }
            break;
        case EDIT:
            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            if (true) {
                if (Shapes.size() == 0) {
                    cout << "Изменять нечего, вектор полигонов пустой!" << endl;
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
                else if (true) {
                    cout << "Введите номер изменяемого элемента от 1 до " << Shapes.size() << endl;
                    cin >> editing_number;//ввод порядкового номера для удобста счета от 1
                    editing_number--; // последующее изменение n под номер данного елемента
                    if (dynamic_cast<const Polygon*>(Shapes[editing_number]) != nullptr) {
                        auto casted = dynamic_cast<const Polygon*>(Shapes[editing_number]);
                        Polygon a = *casted;
                        int n = a.verticesCount();
                        if (n == 3) {
                            currentMenuState = TRIANGLE;
                            glutPostRedisplay();
                        }
                        else if (n == 4) {
                            vector<Point> Verts = a.getVertices();
                            double a = dist(Verts[0], Verts[1]), b = dist(Verts[1], Verts[2]), c = dist(Verts[2], Verts[3]), d = dist(Verts[3], Verts[0]);
                            if (equal(a, b) && equal(b, c) && equal(c, d) && equal(a, d)) {
                                currentMenuState = SQUARE;
                                glutPostRedisplay();
                            }
                            else if (equal(a, c) && equal(b, d)) {
                                currentMenuState = RECTANGLE;
                                glutPostRedisplay();
                            }
                            else {
                                currentMenuState = POLYGON;
                                glutPostRedisplay();
                            }
                        }
                        else if (n > 4) {
                            currentMenuState = POLYGON;
                            glutPostRedisplay();
                        }
                    }
                    else if (dynamic_cast<const Circle*>(Shapes[editing_number]) != nullptr) {
                        currentMenuState = CIRCLE;
                        glutPostRedisplay();
                    }
                    else if (dynamic_cast<const Ellipse*>(Shapes[editing_number]) != nullptr) {
                        currentMenuState = ELLIPSE;
                        glutPostRedisplay();
                    }
                }
            }
            break;
        case DELETE:
            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            if (true) {
                if (Shapes.size() == 0) {
                    cout << "Удалять нечего, вектор фигур пустой!" << endl;
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
                else if (true) {
                    cout << "Введите номер удаляемого элемента от 1 до " << Shapes.size() << endl;
                    cin >> editing_number;//ввод порядкового номера для удобста счета от 1
                    editing_number--; // последующее изменение n под номер данного елемента
                    if (editing_number == Shapes.size() - 1) {
                        Shapes.pop_back();
                    }
                    else {
                        for (int i = editing_number; i < Shapes.size() - 1; ++i) {
                            Shapes[i] = Shapes[i + 1];
                        }
                        Shapes.pop_back();
                    }
                    editing_number = -1;
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
            }
            break;
        case ISCONGRUENT:
            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            if (true) {
                if (Shapes.size() < 2) {
                    cout << "Сравнивать нечего, недостаточно фигур!" << endl;
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
                else if (true) {
                    cout << "Введите номера сравниваемых эллементов от 1 до " << Shapes.size() << endl;
                    int n, m;
                    cin >> n >> m;
                    n--; m--;
                    if (Shapes[n]->isCongruentTo(*Shapes[m])) {
                        cout << "Фигуры равны при наложении" << endl;
                    }
                    else {
                        cout << "Фигуры не равны при наложении" << endl;
                    }
                    currentMenuState = MAIN;
                    glutPostRedisplay();

                }
            }
            break;
        case ISSIMILAR:
            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            if (true) {
                if (Shapes.size() < 2) {
                    cout << "Сравнивать нечего, недостаточно фигур!" << endl;
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
                else if (true) {
                    cout << "Введите номера сравниваемых эллементов от 1 до " << Shapes.size() << endl;
                    int n, m;
                    cin >> n >> m;
                    n--; m--;
                    if (Shapes[n]->isSimilarTo(*Shapes[m])) {
                        cout << "Фигуры подобны" << endl;
                    }
                    else {
                        cout << "Фигуры не подобны" << endl;
                    }
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
            }
            break;
        case HOMOTHETY:
            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            if (true) {
                if (Shapes.size() == 0) {
                    cout << "Гомотетию применить не к чему, недостаточно фигур!" << endl;
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
                else if (true) {
                    cout << "Введите номер элемента для которого будет применена гомотетия: от 1 до " << Shapes.size() << endl;
                    int n;
                    cin >> n;
                    n--;
                    cout << "Введите координаты центра гомотетии и коэффициент: " << endl;
                    double x, y, k;
                    cin >> x >> y >> k;
                    Point a(x, y);
                    Shapes[n]->scale(a, k);
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
            }
            break;
        case ROTATE:
            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            if (true) {

                if (Shapes.size() == 0) {
                    cout << "Поворачивать нечего, недостаточно фигур!" << endl;
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
                else if (true) {
                    cout << "Введите номер элемента для которого будет применен поворот: от 1 до " << Shapes.size() << endl;
                    int n;
                    cin >> n;
                    n--;
                    cout << "Введите координаты центра поворота и угол: " << endl;;
                    double x, y, deg;
                    cin >> x >> y >> deg;
                    deg = deg_to_rad(deg);
                    Point a(x, y);
                    for (int i = 0; i < 228; ++i) {
                        Shapes[n]->rotate(a, deg / 4);
                    }
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
            }
            break;
        case CONTAINP:
            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            if (true) {

                if (Shapes.size() == 0) {
                    cout << "Проверять нечего, недостаточно фигур!" << endl;
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
                else {
                    cout << "Введите номер фигуры проверки от 1 до " << Shapes.size();
                    int n;
                    cin >> n;
                    n--;
                    cout << "Введите координаты точки проверки" << endl;
                    double x, y;
                    cin >> x >> y;
                    Point a(x, y);
                    if (Shapes[n]->containsPoint(a)) {
                        cout << "Точка внутри фигуры" << endl;
                    }
                    else {
                        cout << "Точка находится вне фигуры" << endl;
                    }
                    currentMenuState = MAIN;
                    glutPostRedisplay();
                }
            }
            break;
        case POLYGON:

            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            if (true) {
                cout << "Введите колличество вершин многоугольника" << endl;
                int n;
                cin >> n;
                vector <Point> dots;
                for (int i = 0; i < n; i++) {
                    double x, y;
                    cin >> x >> y;
                    dots.push_back(Point(x, y));
                }
                if (editing_number == -1) {
                    Shapes.push_back(new Polygon(dots));
                }
                else {
                    Shapes[editing_number] = new Polygon(dots);
                    editing_number = -1;
                }
                currentMenuState = MAIN;
                glutPostRedisplay();
            }


            break;
        case RECTANGLE:
            if (to_Main_Menu.isButtonHovered(najatie))
            {
                // переключаем состояние меню на MAIN
                currentMenuState = MAIN;
                // обновляем сцену
                glutPostRedisplay();
            }
            if (true) {
                cout << "Введите 2 вершины и коэффициент отнощения сторон прямоугольника" << endl;
                double x1, y1, x2, y2, k;
                cin >> x1 >> y1 >> x2 >> y2 >> k;
                if (editing_number == -1) {
                    Shapes.push_back(new Rectangle(Point(x1, y1), Point(x2, y2), k));
                }
                else {
                    Shapes[editing_number] = new Rectangle(Point(x1, y1), Point(x2, y2), k);
                    editing_number = -1;
                }

                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            break;
        case SQUARE:
            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            if (true) {
                cout << "Введите 2 вершины квадрата" << endl;
                double x1, y1, x2, y2;
                cin >> x1 >> y1 >> x2 >> y2;
                if (editing_number == -1) {
                    Shapes.push_back(new Square(Point(x1, y1), Point(x2, y2)));
                }
                else {
                    Shapes[editing_number] = new Square(Point(x1, y1), Point(x2, y2));
                    editing_number = -1;
                }

                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            break;
        case TRIANGLE:

            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            if (true) {
                cout << "Введите 3 вершины треуголька" << endl;
                double x1, y1, x2, y2, x3, y3;
                cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
                vector <Point> dots;
                dots.push_back(Point(x1, y1));
                dots.push_back(Point(x2, y2));
                dots.push_back(Point(x3, y3));
                if (editing_number == -1) {
                    Shapes.push_back(new Triangle(dots));
                }
                else {
                    Shapes[editing_number] = new Triangle(dots);
                    editing_number = -1;
                }

                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            break;

        case ELLIPSE:

            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            if (true) {
                cout << "Введите 2 вершины фокусов и расстояние" << endl;
                double x1, y1, x2, y2, r;
                cin >> x1 >> y1 >> x2 >> y2 >> r;
                if (editing_number == -1) {
                    Shapes.push_back(new Ellipse(Point(x1, y1), Point(x2, y2), r));
                }
                else {
                    Shapes[editing_number] = new Ellipse(Point(x1, y1), Point(x2, y2), r);
                    editing_number = -1;
                }

                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            break;

        case CIRCLE:
            if (to_Main_Menu.isButtonHovered(najatie))
            {
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            if (true) {
                cout << "Введите центр круга и радиус" << endl;
                double x1, y1, r;
                cin >> x1 >> y1 >> r;
                if (editing_number == -1) {
                    Shapes.push_back(new Circle(Point(x1, y1), r));
                }
                else {
                    Shapes[editing_number] = new Circle(Point(x1, y1), r);
                    editing_number = -1;
                }
                currentMenuState = MAIN;
                glutPostRedisplay();
            }
            break;
        }
    }
}



// УРААААААААА рисование сцены
void RenderScene(void) {
    setlocale(LC_ALL, "rus");
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f); // цвет фона окна
    glClear(GL_COLOR_BUFFER_BIT);
    DrawOs();
    bPolygon.setColor(0.9, 0.0, 0.5);
    bEllipse.setColor(1.0, 0.5, 0.3);
    bCircle.setColor(0.2, 1.0, 1.0);
    bRectangle.setColor(0.6, 1.0, 0.1);
    bSquare.setColor(0.0, 0.2, 1.0);
    bTriangle.setColor(0.8, 0.8, 0.2);

    to_Main_Menu.setColor(1.0, 0.0, 0.0);
    Create.setColor(0.0, 1.0, 0.0);
    Edit.setColor(1.0, 1.0, 0.0);
    Info.setColor(0.1, 0.6, 1.0);
    Delete.setColor(0.8, 0.8, 0.8);
    isCongruent.setColor(0.6, 1.0, 0.1);
    isSimilar.setColor(0.2, 1.0, 1.0);
    Homothety.setColor(0.9, 0.0, 0.5);
    Rotate.setColor(0.8, 0.8, 0.2);
    ContainP.setColor(1.0, 0.5, 0.3);
    Exit.setColor(0.6, 1.0, 0.1);

    switch (currentMenuState)
    {
    case MAIN:
        Info.drawButton();
        Create.drawButton();
        Edit.drawButton();
        Delete.drawButton();
        isCongruent.drawButton();
        isSimilar.drawButton();
        Homothety.drawButton();
        Rotate.drawButton();
        ContainP.drawButton();
        Exit.drawButton();
        break;
    case CREATION:
        bPolygon.drawButton();
        bEllipse.drawButton();
        bCircle.drawButton();
        bRectangle.drawButton();
        bSquare.drawButton();
        bTriangle.drawButton();
        to_Main_Menu.drawButton();
        break;
    case INFO:
        to_Main_Menu.drawButton();
        break;
    case DELETE:
        to_Main_Menu.drawButton();
        break;
    case EDIT:
        to_Main_Menu.drawButton();
        break;
    case ISCONGRUENT:
        to_Main_Menu.drawButton();
        break;
    case ISSIMILAR:
        to_Main_Menu.drawButton();
        break;
    case HOMOTHETY:
        to_Main_Menu.drawButton();
        break;
    case ROTATE:
        to_Main_Menu.drawButton();
        break;
    case CONTAINP:
        to_Main_Menu.drawButton();
        break;
    case POLYGON:
        to_Main_Menu.drawButton();
        break;
    case ELLIPSE:
        to_Main_Menu.drawButton();
        break;
    case CIRCLE:
        to_Main_Menu.drawButton();
        break;
    case RECTANGLE:
        to_Main_Menu.drawButton();
        break;
    case SQUARE:
        to_Main_Menu.drawButton();
        break;
    case TRIANGLE:
        to_Main_Menu.drawButton();
        break;
    }

    if (Shapes.size() != 0) {
        for (size_t i = 0; i < Shapes.size(); i++) {
            Shapes[i]->draw();
        }
    }


    glutSwapBuffers();

}


// установка состояния рендеринга (визуализации)
void SetupRC(void)
{

    // устанавливаем синий цвет очистки 
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

}
void Timer(int value) {

    //glutTimerFunc(0.00001, TimerFunction, 1);
}

// Вызывается библиотекой GLUT при изменении размеров окна
// приложения. Осталась такой же, как в примере GLRect,
// только в вызовы glOrtho() поставили переменные
void ChangeSize(int width, int height)
{
    GLfloat aspectRatio;

    // предотвращаем деление на нуль
    if (height == 0)
        height = 1;

    // устанавливаем поле просмотра с размерами окна
    glViewport(0, 0, width, height);

    // устанавливает матрицу преобразования в режим проецирования
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-windowWidth, windowWidth, -windowHeight, windowHeight, 1.0, -1.0);
    // устанавливаем размеры перспективы (отсекающего объема)
    // (left, right, bottom, top, near, far)
    aspectRatio = (GLfloat)width / (GLfloat)height;
    if (width <= height)
    {
        windowWidth = 100;
        windowHeight = 100 / aspectRatio;
        glOrtho(-100.0, 100.0,
            -windowHeight, windowHeight, 1.0, -1.0);
    }
    else
    {
        windowWidth = 100 * aspectRatio;
        windowHeight = 100;
        glOrtho(-windowWidth, windowWidth,
            -100.0, 100.0, 1.0, -1.0);
    }

    // восстановливает матрицу преобразования в исходный режим вида
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


int main(int argc, char* argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1000, 1000); // размер окна
    glutCreateWindow("Template"); // создание окна, его название
    glutDisplayFunc(RenderScene);
    glutReshapeFunc(ChangeSize);
    glutMouseFunc(mouseClickHandler);
    srand(time(NULL));

    SetupRC();
    glutMainLoop();

}


/* Обрабатывает сообщения от клавиатуры */
void keyboardFunc(unsigned char key, int x, int y)
{

    if (key == 27)
        exit(0);

}