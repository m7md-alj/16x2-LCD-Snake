#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <random>

// LCD constants
const int CELL_WIDTH = 5;
const int CELL_HEIGHT = 8;
const int LCD_WIDTH = 16 * 5;
const int LCD_HEIGHT = 2 * 8;

// PINS
const int LEFT = 1; // turns the snake to the left
const int RIGHT = 2; // turns the snake to the right
const int ATE_BUZZER = 6; // Buzzer that buzzes, if metabolizm happens

// I2C pins
const int LCD_SDA = 4;
const int LCD_SCL = 5;

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);


struct Position {
  int x; // dictates columns
  int y; // dictates rows
};

enum Direction {Up , Right, Down, Left};

class Snake {
  private:
    Position pos = {LCD_WIDTH / 2, LCD_HEIGHT / 2}; // Starts at center
    Direction dir = Direction::Right; // Default starting direction
    int speed = 1;
    int length;
  public:
    static constexpr int DEFAULT_LENGTH = 4;

    void lookRight() {
      switch (this->dir)
      {
      case Direction::Left:
        this->dir = Direction::Up;
        break;
      case Direction::Up:
        this->dir = Direction::Right;
        break;
      case Direction::Right:
        this->dir = Direction::Down;
        break;
      case Direction::Down:
        this->dir = Direction::Left;
        break;
      }
    }

    void lookLeft() {
      switch (this->dir)
      {
      case Direction::Left:
        this->dir = Direction::Down;
        break;
      case Direction::Down:
        this->dir = Direction::Right;
        break;
      case Direction::Right:
        this->dir = Direction::Up;
        break;
      case Direction::Up:
        this->dir = Direction::Left;
        break;
      }
    }
};

// Apple
class Apple {
  private:
    Position pos;
  public:
    Apple() {
      const int x = esp_random() % LCD_WIDTH;
      const int y = esp_random() & LCD_HEIGHT;
      this->pos = {x, y};
    }

    const Position& getPosition() const {
        return this->pos;
    }
};

Snake BelovedSnake;

void setup() {
  Serial.begin(115200);
  Wire.begin(LCD_SDA, LCD_SCL);

  pinMode(LEFT, INPUT_PULLUP); // pull up so a resistor is not needed
  pinMode(RIGHT, INPUT_PULLUP);
  pinMode(ATE_BUZZER, OUTPUT);

  lcd.init();
  lcd.backlight();
}

void loop() {
}