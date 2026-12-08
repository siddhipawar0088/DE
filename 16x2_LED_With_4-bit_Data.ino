#include <LiquidCrystal.h>

LiquidCrystal lcd_1(12, 11, 5, 4, 3, 2);

void setup()
{
  lcd_1.begin(16, 2); // Set up the number of columns and rows on the LCD.

  // Print your name on the first row (row 0)
  lcd_1.print("Piyush patil");

  // Set the cursor to column 0, line 1 (the second row)
  lcd_1.setCursor(0, 1);
  
  // Print your roll number
  lcd_1.print("71"); 
}

void loop()
{
  // The loop stays empty because the text does not need to update continuously
}
