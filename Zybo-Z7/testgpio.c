#include <gpiod.h>
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>

#define CHIP_NAME "gpiochip0"
#define MIO07 7
#define MIO50 50
#define MIO51 51

int main(void) {
  struct gpiod_chip *chip;
  struct gpiod_line *led_line, *btn0_line, *btn1_line;
  int btn0, btn1;
  bool run = true;
  chip = gpiod_chip_open_by_name(CHIP_NAME);
  if (!chip) {
    perror("Failed to open gpiochip");
    return 1;
  }
  led_line  = gpiod_chip_get_line(chip, MIO07);
  btn0_line = gpiod_chip_get_line(chip, MIO50);
  btn1_line = gpiod_chip_get_line(chip, MIO51);
  if (!led_line || !btn0_line || !btn1_line) {
    perror("Failed to get GPIO lines");
    return 1;
  }
  gpiod_line_request_output(led_line, "led", 0);
  gpiod_line_request_input(btn0_line, "btn0");
  gpiod_line_request_input(btn1_line, "btn1");
  printf("Running... (press both buttons to exit)\n");
  while (run) {
    btn0 = gpiod_line_get_value(btn0_line);
    btn1 = gpiod_line_get_value(btn1_line);
    int led_val = (btn0 || btn1) ? 1 : 0;
    gpiod_line_set_value(led_line, led_val);
    if (btn0 && btn1) {
      run = false;
    }
    usleep(100000);
  }
  printf("exit\n");
  gpiod_line_release(led_line);
  gpiod_line_release(btn0_line);
  gpiod_line_release(btn1_line);
  gpiod_chip_close(chip);
  return 0;
}
