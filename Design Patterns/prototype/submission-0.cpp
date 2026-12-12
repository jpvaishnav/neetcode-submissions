/*
solved by visualisation
*/

class Shape {
public:
    virtual ~Shape() {}
    virtual Shape* clone() const = 0;
};

class Rectangle : public Shape {
private:
    int width;
    int height;

public:
    Rectangle(int w, int h) : width(w), height(h) {}

    int getWidth() const {
        return width;
    }

    int getHeight() const {
        return height;
    }

    Shape* clone() const override {
        // Write your code here
        Shape* newRect = new Rectangle(width, height);
        return newRect;
    }
};

class Square : public Shape {
private:
    int length;

public:
    Square(int l) : length(l) {}

    int getLength() const {
        return length;
    }

    Shape* clone() const override {
        // Write your code here
        Shape* newSquare = new Square(length);
        return newSquare;
    }
};

class Test {
public:
    vector<Shape*> cloneShapes(const vector<Shape*>& shapes) {
        // Write your code here
        vector<Shape*> clonedShapes;
        for(auto shape: shapes)
        {
            Shape* clonedShape = shape->clone();
            clonedShapes.push_back(clonedShape);
        }
        return clonedShapes;
    }
};
