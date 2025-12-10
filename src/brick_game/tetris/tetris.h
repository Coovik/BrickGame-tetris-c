#ifndef TETRIS_H
#define TETRIS_H

#include <stdbool.h>

/** @brief Ширина игрового поля в клетках */
#define FIELD_WIDTH 10
/** @brief Высота игрового поля в клетках */
#define FIELD_HEIGHT 20
/** @brief Множитель ширины клетки (2 символа на клетку) */
#define PXL 2
/** @brief Ширина экрана в символах */
#define SCREEN_W (FIELD_WIDTH * PXL)
/** @brief Высота экрана в строках */
#define SCREEN_H FIELD_HEIGHT

/**
 * @brief Действия пользователя
 */
typedef enum {
  Start,     /**< Начать игру / снять с паузы */
  Pause,     /**< Поставить на паузу */
  Terminate, /**< Завершить игру */
  Left,      /**< Движение влево */
  Right,     /**< Движение вправо */
  Up,        /**< Поворот фигуры */
  Down,      /**< Ускоренное падение */
  Action     /**< Не используется */
} UserAction_t;

/**
 * @brief Структура с текущим состоянием игры
 */
typedef struct {
  int **field; /**< Игровое поле FIELD_HEIGHT x FIELD_WIDTH */
  int **next;  /**< Матрица 4x4 для следующей фигуры */
  int score;   /**< Текущий счёт */
  int high_score; /**< Рекорд */
  int level;      /**< Текущий уровень (1–10) */
  int speed;      /**< Задержка падения в мс */
  int pause; /**< 0 — игра, 1 — пауза, 2 — игра окончена */
} GameInfo_t;

/** @brief Глобальное состояние игры */
extern GameInfo_t game;

/** @brief Все 7 тетромино в 4 поворотах */
extern const int tetrominoes[7][4][4][4];

/**
 * @brief Текущая падающая фигура
 */
typedef struct {
  int x; /**< X координата левого верхнего угла */
  int y; /**< Y координата */
  int type;     /**< Тип фигуры (0–6) */
  int rotation; /**< Поворот (0–3) */
} Tetromino;

/** @brief Текущая и следующая фигура */
extern Tetromino current;
extern Tetromino next_tet;

/**
 * @brief Инициализация игры (выделение памяти, загрузка рекорда)
 */
void get_game_info(void);

/**
 * @brief Обработка ввода пользователя
 * @param action Действие
 * @param hold Зажата ли клавиша (не используется)
 */
void userInput(UserAction_t action, bool hold);

/**
 * @brief Обновление состояния игры (падение, таймер)
 * @return Текущее состояние игры
 */
GameInfo_t updateCurrentState(void);

int collision(int dx, int dy, int drot);
void attach(void);
void clear_lines(void);
void save_highscore(void);
void load_highscore(void);
void spawn_next(void);
#endif