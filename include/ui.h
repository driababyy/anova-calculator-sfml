#ifndef UI_H
#define UI_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "anova.h"

class InputField {
public:
    InputField(float x, float y, float width, float height, const std::string& label);
    
    void draw(sf::RenderWindow& window);
    void handleInput(char c);
    void handleBackspace();
    void clear();
    std::string getValue() const;
    bool isActive() const;
    void setActive(bool active);
    sf::FloatRect getBounds() const;
    void setPosition(float x, float y);

private:
    sf::RectangleShape box;
    sf::Text text;
    sf::Text labelText;
    std::string value;
    bool active;
    float x, y, width, height;
};

class Button {
public:
    Button(float x, float y, float width, float height, const std::string& label);
    
    void draw(sf::RenderWindow& window);
    bool isClicked(float mouseX, float mouseY) const;
    sf::FloatRect getBounds() const;
    void setPosition(float x, float y);

private:
    sf::RectangleShape shape;
    sf::Text text;
};

class AnovaUI {
public:
    AnovaUI();
    ~AnovaUI();
    
    void run();

private:
    sf::RenderWindow window;
    sf::Font font;
    AnovaCalculator calculator;
    
    std::vector<InputField> groupInputs;
    std::vector<std::string> groupLabels;
    Button addGroupButton;
    Button calculateButton;
    Button clearButton;
    
    AnovaResult lastResult;
    bool hasResult;
    
    float scrollOffset;
    
    // Methods
    void handleEvents();
    void update();
    void draw();
    void drawResults();
    void drawInputs();
    void drawButtons();
    void addNewGroup();
    void calculateAnova();
    bool loadFont();
};

#endif // UI_H