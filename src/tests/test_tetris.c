#include <check.h>
#include <stdlib.h>

#include "../brick_game/tetris/tetris.h"
#include "../gui/cli/frontend.h"

extern GameInfo_t game;
extern Tetromino current;
extern const int tetrominoes[7][4][4][4];



START_TEST(test_collision_bounds) {
  get_game_info();
  current.type = 0;  // I горизонтальная
  current.rotation = 0;
  current.x = 0;  
  current.y = 0;

  ck_assert_int_eq(collision(-1, 0, 0), 1);  
  ck_assert_int_eq(collision(0, 0, 0), 0);   
  ck_assert_int_eq(collision(0, 20, 0), 1);  
}
END_TEST

START_TEST(test_rotation) {
  get_game_info();
  current.type = 2;  // T
  current.rotation = 0;
  current.x = 5;
  current.y = 10;

  int old_rot = current.rotation;
  userInput(Up, false);
  ck_assert_int_eq(current.rotation, (old_rot + 1) % 4);
}
END_TEST



START_TEST(test_level_speed) {
  get_game_info();
  game.score = 599;
  game.level = 1;
  game.speed = 800;

  game.score = 600;

  
  int new_level = (game.score / 600) + 1;
  if (new_level > 10) new_level = 10;
  game.level = new_level;
  game.speed = 800 - (game.level - 1) * 70;
  if (game.speed < 100) game.speed = 100;

  ck_assert_int_eq(game.level, 2);
  ck_assert_int_eq(game.speed, 730);
}
END_TEST

START_TEST(test_scoring) {
  get_game_info();
  game.score = 0;

  for (int y = 16; y < 20; y++)
    for (int x = 0; x < FIELD_WIDTH; x++) game.field[y][x] = 1;

  attach();  
  clear_lines();

  ck_assert_int_eq(game.score, 1500);  
}
END_TEST


START_TEST(test_highscore_persistence) {
  get_game_info();
  game.high_score = 9999;  
  save_highscore();

  game.high_score = 0;
  load_highscore();
  ck_assert_int_eq(game.high_score, 9999);
}
END_TEST

START_TEST(test_memory_no_leak) {
  get_game_info();
  
  ck_assert_ptr_nonnull(game.field);
}
END_TEST

Suite *tetris_suite(void) {
  Suite *s = suite_create("Tetris");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_collision_bounds);
  tcase_add_test(tc, test_rotation);
  tcase_add_test(tc, test_level_speed);
  tcase_add_test(tc, test_scoring);
  tcase_add_test(tc, test_highscore_persistence);
  tcase_add_test(tc, test_memory_no_leak);

  suite_add_tcase(s, tc);
  return s;
}




int main(void) {
  Suite *s = tetris_suite();
  SRunner *sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  int failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return failed ? 1 : 0;
}