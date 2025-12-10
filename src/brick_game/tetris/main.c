#include <ncurses.h>

#include "../../gui/cli/frontend.h"
#include "tetris.h"

/**
 * @brief Главная функция программы — точка входа
 *
 * Инициализирует ncurses, запускает игру, обрабатывает ввод,
 * вызывает обновление логики и отрисовку.
 *
 * @return 0 при нормальном завершении
 */
int main(void) {
  /* Инициализация ncurses */
  initscr();
  noecho();
  curs_set(0);
  cbreak();
  keypad(stdscr, TRUE);
  timeout(50);  // неблокирующий getch() каждые 50 мс
  start_color();

  /* Инициализация цветовых пар (1–7 — цвета фигур) */
  for (int i = 1; i <= 7; i++) init_pair(i, COLOR_BLACK, i);

  /* Инициализация игрового состояния (один раз) */
  get_game_info();

  /* ==================== Основной игровой цикл ==================== */
  while (game.pause != 2)  // пока не Game Over
  {
    render_all();  // отрисовка
    refresh();     // обновление экрана

    /* Обработка ввода */
    int ch = getch();
    if (ch != ERR) {
      if (ch == KEY_LEFT || ch == 'a' || ch == 'A') userInput(Left, false);
      if (ch == KEY_RIGHT || ch == 'd' || ch == 'D') userInput(Right, false);
      if (ch == KEY_DOWN || ch == 's' || ch == 'S') userInput(Down, false);
      if (ch == KEY_UP || ch == 'w' || ch == 'W') userInput(Up, false);
      if (ch == 'p' || ch == 'P' || ch == ' ') userInput(Pause, false);
      if (ch == 'q' || ch == 'Q') userInput(Terminate, false);
    }

    /* Обновление игровой логики (падение, таймер, уровни и т.д.) */
    updateCurrentState();
  }

  /* Завершение ncurses */
  endwin();

  return 0;
}