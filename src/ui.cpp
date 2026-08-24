#include "ui.h"
#include <sstream>
#include <iostream>
#include <sstream>

// InputField Implementation
InputField::InputField(float x, float y, float width, float height, const std::string& label)
    : x(x), y(y), width(width), height(height), active(false) {
    box.setSize(sf::Vector2f(width, height));
    box.setPosition(x, y);
    box.setFillColor(sf::Color::White);
    box.setOutlineThickness(2.f);
    box.setOutlineColor(sf::Color::Black);
    
    text.setCharacterSize(14);
    text.setFillColor(sf::Color::Black);
    text.setPosition(x + 5, y + 5);
    
    labelText.setString(label);
    labelText.setCharacterSize(12);
    labelText.setFillColor(sf::Color::Black);
    labelText.setPosition(x, y - 20);
}

void InputField::draw(sf::RenderWindow& window) {
    if (active) {
        box.setOutlineColor(sf::Color::Blue);
        box.setOutlineThickness(3.f);
    } else {
        box.setOutlineColor(sf::Color::Black);
        box.setOutlineThickness(2.f);
    }
    
    window.draw(box);
    window.draw(labelText);
    window.draw(text);
}

void InputField::handleInput(char c) {
    if (active && value.length() < 50) {
        value += c;
        text.setString(value);
    }
}

void InputField::handleBackspace() {
    if (active && !value.empty()) {
        value.pop_back();
        text.setString(value);
    }
}

void InputField::clear() {
    value.clear();
    text.setString(value);
}

std::string InputField::getValue() const {
    return value;
}

bool InputField::isActive() const {
    return active;
}

void InputField::setActive(bool active) {
    this->active = active;
}

sf::FloatRect InputField::getBounds() const {
    return box.getGlobalBounds();
}

void InputField::setPosition(float x, float y) {
    this->x = x;
    this->y = y;
    box.setPosition(x, y);
    text.setPosition(x + 5, y + 5);
    labelText.setPosition(x, y - 20);
}

// Button Implementation
Button::Button(float x, float y, float width, float height, const std::string& label)
    : shape(sf::Vector2f(width, height)) {
    shape.setPosition(x, y);
    shape.setFillColor(sf::Color::Cyan);
    shape.setOutlineThickness(2.f);
    shape.setOutlineColor(sf::Color::Black);
    
    text.setString(label);
    text.setCharacterSize(14);
    text.setFillColor(sf::Color::Black);
    text.setPosition(x + 10, y + 8);
}

void Button::draw(sf::RenderWindow& window) {
    window.draw(shape);
    window.draw(text);
}

bool Button::isClicked(float mouseX, float mouseY) const {
    return shape.getGlobalBounds().contains(mouseX, mouseY);
}

sf::FloatRect Button::getBounds() const {
    return shape.getGlobalBounds();
}

void Button::setPosition(float x, float y) {
    shape.setPosition(x, y);
    text.setPosition(x + 10, y + 8);
}

// AnovaUI Implementation
AnovaUI::AnovaUI()
    : window(sf::VideoMode(1000, 700), "ANOVA Calculator - SFML"),
      addGroupButton(20, 20, 150, 40, "Add Group"),
      calculateButton(180, 20, 150, 40, "Calculate"),
      clearButton(340, 20, 150, 40, "Clear"),
      hasResult(false),
      scrollOffset(0) {
    window.setFramerateLimit(60);
    
    if (!loadFont()) {
        std::cerr << "Warning: Could not load font. Using default." << std::endl;
    }
    
    // Add initial input field
    addNewGroup();
}

AnovaUI::~AnovaUI() {}

bool AnovaUI::loadFont() {
    // Try common font locations
    std::vector<std::string> fontPaths = {
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "C:\\Windows\\Fonts\\arial.ttf",
        "/System/Library/Fonts/Helvetica.ttc",
        "./arial.ttf",
        "./LiberationSans-Regular.ttf"
    };
    
    for (const auto& path : fontPaths) {
        if (font.loadFromFile(path)) {
            text.setFont(font);
            labelText.setFont(font);
            for (auto& btn : {&addGroupButton, &calculateButton, &clearButton}) {
                // Font is already set in button constructor via member variable
            }
            return true;
        }
    }
    
    return false;
}

void AnovaUI::addNewGroup() {
    float y_pos = 80 + (groupInputs.size() * 60);
    std::string label = "Group " + std::to_string(groupInputs.size() + 1) + " (comma-separated values):";
    groupInputs.emplace_back(20, y_pos, 500, 35, label);
    groupLabels.push_back(label);
}

void AnovaUI::calculateAnova() {
    calculator.clear();
    
    // Parse input fields
    for (const auto& input : groupInputs) {
        std::string value = input.getValue();
        if (value.empty()) continue;
        
        std::vector<double> group;
        std::stringstream ss(value);
        std::string item;
        
        while (std::getline(ss, item, ',')) {
            try {
                group.push_back(std::stod(item));
            } catch (...) {
                // Skip invalid values
            }
        }
        
        if (!group.empty()) {
            calculator.addGroup(group);
        }
    }
    
    lastResult = calculator.calculate();
    hasResult = lastResult.is_valid;
}

void AnovaUI::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        switch (event.type) {
            case sf::Event::Closed:
                window.close();
                break;
            case sf::Event::MouseButtonPressed:
                if (event.mouseButton.button == sf::Mouse::Left) {
                    float mouseX = event.mouseButton.x;
                    float mouseY = event.mouseButton.y;
                    
                    // Check buttons
                    if (addGroupButton.isClicked(mouseX, mouseY)) {
                        addNewGroup();
                    } else if (calculateButton.isClicked(mouseX, mouseY)) {
                        calculateAnova();
                    } else if (clearButton.isClicked(mouseX, mouseY)) {
                        for (auto& input : groupInputs) {
                            input.clear();
                            input.setActive(false);
                        }
                        hasResult = false;
                    } else {
                        // Check input fields
                        for (auto& input : groupInputs) {
                            if (input.getBounds().contains(mouseX, mouseY)) {
                                input.setActive(true);
                            } else {
                                input.setActive(false);
                            }
                        }
                    }
                }
                break;
            case sf::Event::TextEntered:
                if (event.text.unicode < 128) {
                    char c = static_cast<char>(event.text.unicode);
                    if (c == '\b') {
                        for (auto& input : groupInputs) {
                            if (input.isActive()) {
                                input.handleBackspace();
                            }
                        }
                    } else if (c >= 32) {
                        for (auto& input : groupInputs) {
                            if (input.isActive()) {
                                input.handleInput(c);
                            }
                        }
                    }
                }
                break;
            default:
                break;
        }
    }
}

void AnovaUI::update() {
    // Update logic if needed
}

void AnovaUI::drawInputs() {
    for (auto& input : groupInputs) {
        input.draw(window);
    }
}

void AnovaUI::drawButtons() {
    addGroupButton.draw(window);
    calculateButton.draw(window);
    clearButton.draw(window);
}

void AnovaUI::drawResults() {
    if (!hasResult) return;
    
    sf::Text resultTitle;
    resultTitle.setFont(font);
    resultTitle.setString("ANOVA Results:");
    resultTitle.setCharacterSize(18);
    resultTitle.setFillColor(sf::Color::Black);
    resultTitle.setPosition(600, 80);
    window.draw(resultTitle);
    
    std::vector<std::pair<std::string, std::string>> results;
    
    results.push_back({"Grand Mean:", std::to_string(lastResult.grand_mean).substr(0, 8)});
    results.push_back({"F-Statistic:", std::to_string(lastResult.f_statistic).substr(0, 8)});
    results.push_back({"P-Value:", std::to_string(lastResult.p_value).substr(0, 8)});
    results.push_back({"SS Between:", std::to_string(lastResult.ss_between).substr(0, 8)});
    results.push_back({"SS Within:", std::to_string(lastResult.ss_within).substr(0, 8)});
    results.push_back({"MS Between:", std::to_string(lastResult.ms_between).substr(0, 8)});
    results.push_back({"MS Within:", std::to_string(lastResult.ms_within).substr(0, 8)});
    results.push_back({"DF Between:", std::to_string(lastResult.df_between)});
    results.push_back({"DF Within:", std::to_string(lastResult.df_within)});
    
    float y = 120;
    for (const auto& [label, value] : results) {
        sf::Text resultText;
        resultText.setFont(font);
        resultText.setString(label + " " + value);
        resultText.setCharacterSize(14);
        resultText.setFillColor(sf::Color::Black);
        resultText.setPosition(600, y);
        window.draw(resultText);
        y += 30;
    }
    
    // Significance indicator
    sf::Text sigText;
    sigText.setFont(font);
    if (lastResult.p_value < 0.05) {
        sigText.setString("Significant (p < 0.05)");
        sigText.setFillColor(sf::Color::Green);
    } else {
        sigText.setString("Not Significant (p >= 0.05)");
        sigText.setFillColor(sf::Color::Red);
    }
    sigText.setCharacterSize(14);
    sigText.setPosition(600, y);
    window.draw(sigText);
}

void AnovaUI::draw() {
    window.clear(sf::Color::White);
    
    // Draw title
    sf::Text title;
    title.setFont(font);
    title.setString("ANOVA Calculator");
    title.setCharacterSize(24);
    title.setFillColor(sf::Color::Black);
    title.setPosition(20, -10);
    window.draw(title);
    
    drawButtons();
    drawInputs();
    drawResults();
    
    window.display();
}

void AnovaUI::run() {
    while (window.isOpen()) {
        handleEvents();
        update();
        draw();
    }
}