#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <random>

// LCD constants
const int ROWS = 2;
const int COLS = 16;
const int CELL_WIDTH = 5;
const int CELL_HEIGHT = 8;
const int LCD_WIDTH = COLS * 5;
const int LCD_HEIGHT = ROWS * 8;

typedef unsigned char cell[CELL_HEIGHT];

// The pixels will be scaled, ill call the measurements "grid"
// If a cell on the grid is lit on, it will be drawn using a 4 pixel square
const int GRID_WIDTH = LCD_WIDTH / 2;
const int GRID_HEIGHT = LCD_HEIGHT / 2;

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
    Position pos = {GRID_WIDTH / 2, GRID_HEIGHT / 2}; // Starts at center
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
        case Direction::Up: this->pos.y = (pos.y != GRID_HEIGHT) ? pos.y+1 : 1; break;
        case Direction::Right: this->pos.x = (pos.x != GRID_WIDTH) ? pos.x+1 : 1; break;
        case Direction::Down: this->pos.y = (pos.y != 1) ? pos.y-1 : GRID_HEIGHT; break;
        case Direction::Left: this->pos.x = (pos.x != 1) ? pos.x-1 : GRID_WIDTH; break;
        default: Serial.println("uh oh"); break;
      }
    }
};

Snake BelovedSnake;

void draw(cell cells[ROWS][COLS]) {
  int cycle = 1;
  // A cycle basically uses up all 8 memory slots of the LCD, after drawing the saved slots
  // It overwrites the old ones with new ones and keeps on drawing them instead
  // there are 4 cycles because the lcd has 32 cells, devide that by 8 (maximum saves), you have 4

  for (int i = 0; i < ROWS; i++) {
    for (int placeholder = 0; placeholder < 2; placeholder++) { // repeat this to accumulate cycles
      for (int j = 0; j < COLS/2; j++) { 
        //                     ^cols devided by 2 so it gives us 8, 8 is the maximum, j
        //                      is now used as the memory slot
        int positionalJ = (cycle == 2 || cycle == 4) ? j + 8 : j; /*
          because j now acts as a memory slot we need a way to get the position of the actual cells
          so by adding 8 to j if its the second or 4th cycle (after cycle 1 and 2 the cursor reaches
          half of the screen) we can set the array element this way
        */
        lcd.createChar(j, cells[i][positionalJ]);
        //             ^ j here acts like the memoy slot
        lcd.setCursor(positionalJ,i);
        lcd.write(byte(j));
        //             ^ same thing here

        Serial.printf("pos J: %i, J: %i, I: %i, cycle: %i\n", positionalJ, j, i, cycle);
        delay(500);
      }
      cycle++;
    }
  }
  
  // if this works I am the smarted person ever its 11:37 AM
  // 11:40 AM: it didnt, ill try seeing if the passing is correct using prints
  // 11:50 AM: cells matrix works 100% as intended, the problem still lies within the
  //           stupid memory thing oh my god
  // 12:08 PM: Positoinal J now works exactly as intended but my solution doesnt seem to be woking
  // 12:14 PM: I think ive hit the limit, this way of making the game is OFFICIALLY disontinued :((
  //           Meaning its going to be less cool
}

cell pixels[2][16] = {};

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
    for (int k = 0; k < 8; k++){
      pixels[0][j][k] = 0b11111;
      pixels[1][j][k] = 0b10001;
    }
  }
}

void loop() {
  // Test code
  draw(pixels);
  delay(1000);
}