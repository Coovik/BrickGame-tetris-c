#ifndef FRONTEND_H
#define FRONTEND_H

#include <ncurses.h>

#include "../../brick_game/tetris/tetris.h"

/**
 * @brief Отрисовывает всё игровое поле, информацию и текущую фигуру
 *
 * Вызывается каждый кадр главного цикла игры.
 * Использует ncurses для отрисовки:
 * - рамки игрового поля
 * - зафиксированных блоков
 * - текущей падающей фигуры
 * - следующей фигуры (next)
 * - счёт, уровень, рекорд
 * - сообщения о паузе и игре окончена
 *
 * @note Должна вызываться после updateCurrentState()
 */
void render_all(void);

#endif  // FRONTEND_H