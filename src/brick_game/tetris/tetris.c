#include "tetris.h"

#include <stdio.h> // ← для FILE, fopen highscore
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

/* ====== ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ ====== */
/** @brief Глобальное состояние игры */
GameInfo_t game = {0};
/**
 * @brief Все возможные комбинации фигур
 *
 * Индексы: [тип фигуры][поворот][строка][столбец]
 * 0 = I, 1 = O, 2 = T, 3 = S, 4 = Z, 5 = J, 6 = L
 */
const int tetrominoes[7][4][4][4] = {
    // I (0)
    {{{1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}},
     {{1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}}},
    // O (1)
    {{{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}},
    // T (2)
    {{{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {0, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
     {{0, 0, 0, 0}, {1, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {1, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}}},
    // S (3)
    {{{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 1, 0}, {0, 0, 0, 0}},
     {{0, 0, 0, 0}, {0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}},
     {{1, 0, 0, 0}, {1, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}}},
    // Z (4)
    {{{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 0, 1, 0}, {0, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
     {{0, 0, 0, 0}, {1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {1, 1, 0, 0}, {1, 0, 0, 0}, {0, 0, 0, 0}}},
    // J (5)
    {{{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 1, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
     {{0, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 1, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {0, 1, 0, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}}},
    // L (6)
    {{{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
     {{0, 0, 0, 0}, {1, 1, 1, 0}, {1, 0, 0, 0}, {0, 0, 0, 0}},
     {{1, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}}}};

Tetromino current = {0};
Tetromino next_tet = {0};

int timer = 0;

/* ====== HIGHSCORE ====== */
/** @brief Загрузка рекорда из файла */
void load_highscore(void)
{
   FILE *f = fopen("highscore.txt", "r");
   if (f)
   {
      fscanf(f, "%d", &game.high_score);
      fclose(f);
   }
   else
   {
      game.high_score = 0;
   }
}
/** @brief Сохранение рекорда */
void save_highscore(void)
{
   FILE *f = fopen("highscore.txt", "w");
   if (f)
   {
      fprintf(f, "%d\n", game.high_score);
      fclose(f);
   }
}

/* ====== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====== */
/** @brief Проверка коллизии */
int collision(int dx, int dy, int drot)
{
   int nx = current.x + dx;
   int ny = current.y + dy;
   int rot = (current.rotation + drot + 4) % 4;

   for (int i = 0; i < 4; i++)
   {
      for (int j = 0; j < 4; j++)
      {
         if (tetrominoes[current.type][rot][i][j])
         {
            int fx = nx + j;
            int fy = ny + i;
            if (fx < 0 || fx >= FIELD_WIDTH || fy >= FIELD_HEIGHT)
               return 1;
            if (fy >= 0 && game.field[fy][fx])
               return 1;
         }
      }
   }
   return 0;
}

/** @brief Спавн следующей фигуры */
void spawn_next(void)
{
   current = next_tet;
   current.x = FIELD_WIDTH / 2 - 2;
   current.y = 0;

   next_tet.type = rand() % 7;
   next_tet.rotation = 0;

   for (int i = 0; i < 4; i++)
      for (int j = 0; j < 4; j++)
         game.next[i][j] =
             tetrominoes[next_tet.type][0][i][j] ? next_tet.type + 1 : 0;
}
/** @brief Фиксация фигуры в поле */
void attach(void)
{
   for (int i = 0; i < 4; i++)
      for (int j = 0; j < 4; j++)
         if (tetrominoes[current.type][current.rotation][i][j])
         {
            int fx = current.x + j;
            int fy = current.y + i;
            if (fy >= 0)
               game.field[fy][fx] = current.type + 1;
         }
}
/** @brief Удаление полных линий и начисление очков */
void clear_lines(void)
{
   int lines = 0;
   for (int y = FIELD_HEIGHT - 1; y >= 0; y--)
   {
      int full = 1;
      for (int x = 0; x < FIELD_WIDTH; x++)
         if (!game.field[y][x])
         {
            full = 0;
            break;
         }
      if (full)
      {
         for (int yy = y; yy > 0; yy--)
            memcpy(game.field[yy], game.field[yy - 1], FIELD_WIDTH * sizeof(int));
         memset(game.field[0], 0, FIELD_WIDTH * sizeof(int));
         lines++;
         y++;
      }
   }
   if (lines)
   {
      int points[] = {0, 100, 300, 700, 1500};
      game.score += points[lines] * game.level;

      // ← НОВОЕ: УРОВНИ И HIGHSCORE
      int new_level = (game.score / 600) + 1;
      if (new_level > 10)
         new_level = 10;
      game.level = new_level;

      game.speed = 800 - (game.level - 1) * 70;
      if (game.speed < 100)
         game.speed = 100;

      // Проверяем рекорд
      if (game.score > game.high_score)
      {
         game.high_score = game.score;
         save_highscore();
      }
   }
}

/* ====== ПУБЛИЧНЫЕ ФУНКЦИИ ====== */
/** @brief Инициализация игры */
void get_game_info(void)
{
   if (game.field)
      return; // уже инициализировано

   // ← НОВОЕ: Загружаем highscore
   load_highscore();

   game.field = calloc(FIELD_HEIGHT, sizeof(int *));
   for (int i = 0; i < FIELD_HEIGHT; i++)
      game.field[i] = calloc(FIELD_WIDTH, sizeof(int));

   game.next = calloc(4, sizeof(int *));
   for (int i = 0; i < 4; i++)
      game.next[i] = calloc(4, sizeof(int));

   game.score = 0;
   game.level = 1;
   game.speed = 800;
   game.pause = 0;

   srand(time(NULL));
   next_tet.type = rand() % 7;
   spawn_next(); // заполнит current и game.next
}
/** @brief Обработка ввода */
void userInput(UserAction_t action, bool hold)
{
   (void)hold;
   if (game.pause == 2)
      return;
   if (game.pause == 1 && action != Start && action != Pause)
      return;

   if (action == Start || action == Pause)
   {
      if (game.pause == 1)
         game.pause = 0;
      else if (game.pause == 0)
         game.pause = 1;
      return;
   }
   if (game.pause)
      return;

   switch (action)
   {
   case Left:
      if (!collision(-1, 0, 0))
         current.x--;
      break;
   case Right:
      if (!collision(1, 0, 0))
         current.x++;
      break;
   case Down:
      while (!collision(0, 1, 0))
         current.y++;
      break;
   case Up:
      if (!collision(0, 0, 1))
         current.rotation = (current.rotation + 1) % 4;
      break;
   case Terminate:
      game.pause = 2;
      save_highscore();
      break;
   default:
      break;
   }
}
/** @brief Основной игровой тик */
GameInfo_t updateCurrentState()
{
   if (game.pause || !game.field)
      return game;

   timer++;
   if (timer >= game.speed / 50)
   {
      timer = 0;
      if (collision(0, 1, 0))
      {
         attach();
         clear_lines();
         spawn_next();
         if (collision(0, 0, 0))
         {
            game.pause = 2;
            save_highscore();
         }
      }
      else
      {
         current.y++;
      }
   }
   return game;
}
