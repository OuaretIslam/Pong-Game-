# 🏓 Pong Game

A simple and interactive Pong game built as part of a university project. The game offers multiple difficulty levels, colorful screens, and sound effects to enhance the playing experience.

---

## 🎮 Features
- **Start Screen**: Title screen with a “Press Enter to Start” button.
- **Difficulty Selection**:  
  - Easy → press **K**  
  - Normal → press **G**  
  - Hard → press **V**  
- **Gameplay**:  
  - Classic Pong mechanics with one player vs. computer (AI).  
  - The ball’s speed and AI difficulty depend on the chosen level.  
  - First to score **10 points** wins.  
- **Replay Option**: After finishing, players can start a new game.  
- **Ending Screen**: Quit anytime with **Esc**.  
- **Sound Effects**: Integrated using predefined functions for immersive play.

---

## 🛠️ Technical Details
- **Language**: C
- **Graphics & Rendering**:  
  - `BeginDrawing()` → start rendering frame  
  - `ClearBackground()` → set background color  
  - `DrawRectangle()` → draw paddles and ball  
  - `DrawText()` → display text on screen  
- **Controls & Logic**:  
  - `IsKeyDown()` → check player input  
  - `PlaySound()` → handle sound effects  
  - Score tracking with conditions like:  
    ```c
    if ((leftScore >= 10) || (rightScore >= 10)) {
        // End game
    }
    ```

## 🚀 How to Run
Run the executable and enjoy!
# Pong-Game-
