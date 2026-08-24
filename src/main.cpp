#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <random>
#include <unordered_map>

// LCD constants
const int ROWS = 2;
const int COLS = 16;
const int CELL_WIDTH = 5;
const int CELL_HEIGHT = 8;
const int LCD_WIDTH = COLS * 5;
const int LCD_HEIGHT = ROWS * 8;


enum class Cell {
  Empty,
  Full,
  Apple,
};
// In a function that draws later, it maps each value of the enum to the array
uint8_t empty[8] = {0b00000, 0b00000, 0b0000, 0b0000, 0b0000, 0b0000, 0b0000, 0b0000};
uint8_t full[8] = {0b11111, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111};
uint8_t apple[8] = {0b00000, 0b01110, 0b01110, 0b01110, 0b01110, 0b01110, 0b01110, 0b0000};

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
    Position pos = {COLS / 2, ROWS / 1}; // Starts at center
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
      case Direction::Left: this->dir = Direction::Up; break;
      case Direction::Up: this->dir = Direction::Right; break;
      case Direction::Right: this->dir = Direction::Down; break;
      case Direction::Down: this->dir = Direction::Left; break;
      }
    }

    void lookLeft() {
      switch (this->dir)
      {
      case Direction::Left: this->dir = Direction::Down; break;
      case Direction::Down: this->dir = Direction::Right; break;
      case Direction::Right: this->dir = Direction::Up; break;
      case Direction::Up: this->dir = Direction::Left; break;
      };

    }

    Position getPosition() {
      return this->pos;
    }

    void move() {
      switch (dir)
      {
        case Direction::Up: this->pos.y = (pos.y != ROWS) ? pos.y+1 : 1; break;
        case Direction::Right: this->pos.x = (pos.x != COLS) ? pos.x+1 : 1; break;
        case Direction::Down: this->pos.y = (pos.y != 1) ? pos.y-1 : ROWS; break;
        case Direction::Left: this->pos.x = (pos.x != 1) ? pos.x-1 : COLS; break;
        default: Serial.println("uh oh"); break;
      }
    }
};

Snake BelovedSnake;

void draw(Cell cells[ROWS][COLS]) {

  lcd.createChar(0, empty);
  lcd.createChar(1, full);
  lcd.createChar(2, apple);

  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) { 
      lcd.setCursor(j,i);
      switch (cells[i][j])
      {
        case Cell::Empty:lcd.write(0);break;
        case Cell::Full:lcd.write(1);break;
        case Cell::Apple:lcd.write(2);break;
      }
    }
  }
}

Cell pixels[ROWS][COLS] = {};

void setup() {
  Serial.begin(115200);
  Wire.begin(LCD_SDA, LCD_SCL);

  pinMode(LEFT, INPUT_PULLUP); // pull up so a resistor is not needed
  pinMode(RIGHT, INPUT_PULLUP);
  pinMode(ATE_BUZZER, OUTPUT);

  lcd.init();
  lcd.backlight();

  // test code
  for (int j = 0; j < 16; j++) {
      pixels[0][j] = Cell::Full;
      pixels[1][j] = Cell::Apple;
  }
  draw(pixels);
}

void loop() {
}