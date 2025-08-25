#ifndef MENU_HPP
#define MENU_HPP
#include <vector>
#include <string>
#include <GLUT/glut.h>

class Button;

class Menu {
protected:
    std::vector<Button> buttons;
    int highlightedButton;
    GLuint backgroundTexture;
    virtual void orthographicProjection();
    virtual void undoProjection();
    virtual void enableBlending();
    virtual void disableBlending();
    void renderText(const std::string& text, float x, float y, float scale = 1.0f);
    void clearScreen(float r = 0.0f, float g = 0.0f, float b = 0.0f, float a = 1.0f);
    void renderBackground();
    void renderCommonButton(float x, float y, float width, float height, const std::string& text, bool isHighlighted);
    
public:
    Menu();
    virtual ~Menu();
    bool loadBackgroundTexture(const char* filename); // load background image for the main menu
    virtual void render() = 0;
    virtual void handleKeyUp() = 0; //to navigate through the menu
    virtual void handleKeyDown() = 0;
    virtual int handleKeyEnter() = 0; 
    virtual int getHighlightedButton() const;
    virtual void addButton(float x, float y, float width, float height, const std::string& text);

};

class Button {
public:
    float x, y;           
    float width, height; 
    std::string text;     
    bool isHighlighted; 
    Button(float x = 0.0f, float y = 0.0f, float width = 0.0f, float height = 0.0f, const std::string& text = "") : x(x), y(y), width(width), height(height), text(text), isHighlighted(false) {}
};


#endif
