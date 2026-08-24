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

enum class Direction {Up , Right, Down, Left};

class Snake {
  private:
    Position pos = {LCD_WIDTH / 2, LCD_HEIGHT / 2}; // Starts at center
    int speed = 1;
    Direction dir;
    int length;
  public:
    static const Direction DEFAULT_DIRECTION = Direction::Right;
    static constexpr int DEFAULT_LENGTH = 4;

    Snake() {
      dir = DEFAULT_DIRECTION;
    }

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
      };

    }

    Position getPosition() {
      return this->pos;
    }

    void move() {
      switch (dir)
      {
        case Direction::Up: this->pos.y = (pos.y != LCD_HEIGHT) ? pos.y+1 : 1; break;
        case Direction::Right: this->pos.x = (pos.x != LCD_WIDTH) ? pos.x+1 : 1; break;
        case Direction::Down: this->pos.y = (pos.y != 1) ? pos.y-1 : LCD_HEIGHT; break;
        case Direction::Left: this->pos.x = (pos.x != 1) ? pos.x-1 : LCD_WIDTH; break;
        default: Serial.println("uh oh"); break;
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
  // Test code
  for (int j = 0; j < 4; j++) {
    for (int i = 0; i < 100; i++) {
      BelovedSnake.move();
      auto pos = BelovedSnake.getPosition();
      Serial.printf("(%i, %i)\n", pos.x, pos.y);
      delay(50);
    }
    BelovedSnake.lookRight();
  }
}