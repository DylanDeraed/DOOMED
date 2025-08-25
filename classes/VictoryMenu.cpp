#include "VictoryMenu.hpp"
#include <sstream>
#include <iomanip>

VictoryMenu::VictoryMenu() {
    completionTime = 0.0f; 
    currentLevel = 1; 
    NextLevel = true; 
    bestTime = 0.0f; 
    PersonalBest = false; 
    NewBest = false;
    reset();
}

/*This function will be called at each end of a level and will manage which
button has to appears with respect to the level that has been completed*/
void VictoryMenu::reset() {
    buttons.clear();
    highlightedButton = 0;

    if (NextLevel) {
        buttons.emplace_back(0.0f, -0.1f, 0.5f, 0.12f, "NEXT LEVEL");
        buttons.emplace_back(0.0f, -0.3f, 0.5f, 0.12f, "RESTART LEVEL");
        buttons.emplace_back(0.0f, -0.5f, 0.5f, 0.12f, "MAIN MENU");
    } else {
        buttons.emplace_back(0.0f, -0.2f, 0.5f, 0.12f, "RESTART LEVEL");
        buttons.emplace_back(0.0f, -0.4f, 0.5f, 0.12f, "MAIN MENU");
    }
    buttons[0].isHighlighted = true;

}

void VictoryMenu::setCompletionTime(float time) {
    completionTime = time;
}

void VictoryMenu::setCurrentLevel(int level) {
    currentLevel = level;
}

void VictoryMenu::setNextLevel(bool Next) {
    NextLevel = Next;
}

void VictoryMenu::setPB(float newbestTime, bool persoBest, bool New) {
    bestTime = newbestTime;
    PersonalBest = persoBest;
    NewBest = New;
}

void VictoryMenu::render() {
    clearScreen(0.1f, 0.1f, 0.1f, 1.0f);
    orthographicProjection();
    
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow
    renderText("Victory!", -0.65f, 0.6f, 3.0f); //victory
    
    std::stringstream levelText;
    levelText << "Level " << currentLevel << " completed";
    glColor3f(0.8f, 0.8f, 0.8f); // Light gray
    renderText(levelText.str(), -0.45f, 0.35f, 0.8f); // Level X completed
    
    std::stringstream timeText; //time to complete the level
    int minutes = static_cast<int>(completionTime) / 60;
    int seconds = static_cast<int>(completionTime) % 60;
    int milliseconds = static_cast<int>((completionTime - static_cast<int>(completionTime)) * 100);
    
    timeText << "Time: " << std::setfill('0') << std::setw(2) << minutes << ":"
             << std::setw(2) << seconds << "." << std::setw(2) << milliseconds;
    
    if (NewBest) { //if new best time
        glColor3f(1.0f, 1.0f, 0.0f); // Yellow for new best
        renderText(timeText.str(), -0.25f, 0.25f, 0.6f);
        
        glColor3f(0.0f, 1.0f, 0.0f); // Green
        renderText("NEW PERSONAL BEST", -0.45f, 0.15f, 0.6f); // New personal best
    } else {
        glColor3f(0.0f, 1.0f, 0.0f); // Green
        renderText(timeText.str(), -0.45f, 0.25f, 0.6f); 
        
        if (PersonalBest) { //if not a new best time, compare
            std::stringstream bestTimeText;
            int bestMinutes = static_cast<int>(bestTime) / 60;
            int bestSeconds = static_cast<int>(bestTime) % 60;
            int bestMilliseconds = static_cast<int>((bestTime - static_cast<int>(bestTime)) * 100);
            
            bestTimeText << "Best: " << std::setfill('0') << std::setw(2) << bestMinutes << ":"
                        << std::setw(2) << bestSeconds << "." << std::setw(2) << bestMilliseconds;
            
            glColor3f(0.8f, 0.8f, 0.8f); // Light gray
            renderText(bestTimeText.str(),  -0.25f, 0.15f, 0.6f); //personal best
            
            
            float timeDiff = completionTime - bestTime; //compute the diff between personal best and the time just done
            if (timeDiff > 0) {
                std::stringstream diffText;
                int diffMinutes = static_cast<int>(timeDiff) / 60;
                int diffSeconds = static_cast<int>(timeDiff) % 60;
                int diffMilliseconds = static_cast<int>((timeDiff - static_cast<int>(timeDiff)) * 100);
                
                diffText << "+" << std::setfill('0') << std::setw(2) << diffMinutes << ":"
                        << std::setw(2) << diffSeconds << "." << std::setw(2) << diffMilliseconds;
                
                glColor3f(1.0f, 0.5f, 0.5f); // Light red
                renderText(diffText.str(),0.15f, 0.25f, 0.6f); // diff
            }
        }
    }

    enableBlending();
    for (const auto& button : buttons) {
        renderCommonButton(button.x, button.y, button.width, button.height, 
                          button.text, button.isHighlighted);
    }
    disableBlending();
    undoProjection();
}

void VictoryMenu::handleKeyUp() {
    if (buttons.empty()) return;
    
    buttons[highlightedButton].isHighlighted = false;
    highlightedButton = (highlightedButton - 1 + buttons.size()) % buttons.size();
    buttons[highlightedButton].isHighlighted = true;
}

void VictoryMenu::handleKeyDown() {
    if (buttons.empty()) return;
    
    buttons[highlightedButton].isHighlighted = false;
    highlightedButton = (highlightedButton + 1) % buttons.size();
    buttons[highlightedButton].isHighlighted = true;
}

int VictoryMenu::handleKeyEnter() {
    if (buttons.empty() || highlightedButton >= buttons.size()) return -1;
    
    if (NextLevel) {
        return highlightedButton;
    } else {
        return highlightedButton + 1;
    }
}
