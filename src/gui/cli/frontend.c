#include "frontend.h"

#include <string.h>

/** @brief Внешние глобальные объекты из backend */
extern GameInfo_t game;
extern Tetromino current;
extern const int tetrominoes[7][4][4][4];

/**
 * @brief Возвращает символ ncurses с нужным цветом для блока
 * @param value Значение ячейки (0 — пусто, 1–7 — тип фигуры)
 * @return chtype Символ с цветовой парой или пробел
 */
static chtype get_cell_ch(int value) {
  if (!value) return ' ';
  return ' ' | COLOR_PAIR(value);
}

/**
 * @brief Основная функция отрисовки всего интерфейса
 *
 * Очищает экран и рисует:
 * - границы поля
 * - зафиксированные блоки (двойная ширина)
 * - текущую фигуру (если игра не на паузе)
 * - следующую фигуру
 * - информацию: счёт, уровень, рекорд
 * - сообщения о паузе и окончании игры
 */
void render_all(void) {
  clear();

  /* ==================== Рамка игрового поля ==================== */
  for (int i = 0; i <= SCREEN_H; i++) {
    mvaddch(i, 0, ACS_VLINE);
    mvaddch(i, SCREEN_W + 1, ACS_VLINE);
  }
  for (int i = 0; i <= SCREEN_W + 1; i++) {
    mvaddch(0, i, ACS_HLINE);
    mvaddch(SCREEN_H, i, ACS_HLINE);
  }
  mvaddch(0, 0, ACS_ULCORNER);
  mvaddch(0, SCREEN_W + 1, ACS_URCORNER);
  mvaddch(SCREEN_H, 0, ACS_LLCORNER);
  mvaddch(SCREEN_H, SCREEN_W + 1, ACS_LRCORNER);

  /* ==================== Зафиксированные блоки ==================== */
  for (int y = 0; y < FIELD_HEIGHT; y++) {
    for (int x = 0; x < FIELD_WIDTH; x++) {
      if (game.field[y][x]) {
        chtype ch = get_cell_ch(game.field[y][x]);
        mvaddch(y, x * PXL + 1, ch);
        mvaddch(y, x * PXL + 2, ch);
      }
    }
  }

  /* ==================== Текущая падающая фигура ==================== */
  if (game.pause == 0) {
    int col = current.type + 1;
    chtype ch = ' ' | COLOR_PAIR(col);
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        if (tetrominoes[current.type][current.rotation][i][j]) {
          int sx = (current.x + j) * PXL + 1;
          int sy = current.y + i;
          mvaddch(sy, sx, ch);
          mvaddch(sy, sx + 1, ch);
        }
      }
    }
  }

  /* ==================== Следующая фигура (Next) ==================== */
  mvprintw(2, SCREEN_W + 5, "Next:");
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (game.next[i][j]) {
        chtype ch = get_cell_ch(game.next[i][j] + 1);
        int sx = SCREEN_W + 5 + j * 2;
        mvaddch(i + 4, sx, ch);
        mvaddch(i + 4, sx + 1, ch);
      }
    }
  }

  /* ==================== Информационная панель ==================== */
  mvprintw(9, SCREEN_W + 5, "Score: %d", game.score);
  mvprintw(10, SCREEN_W + 5, "Level: %d", game.level);
  mvprintw(11, SCREEN_W + 5, "High : %d", game.high_score);

  /* ==================== Состояния игры ==================== */
  if (game.pause == 1)
    mvprintw(SCREEN_H / 2, SCREEN_W / 2 - 6, "=== PAUSE ===");
  if (game.pause == 2)
    mvprintw(SCREEN_H / 2, SCREEN_W / 2 - 8, "=== GAME OVER ===");
}