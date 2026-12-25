#include <assert.h>
#include "graffit.c"

static void delete_everyone(void)
{
  while (allUsers != NULL)
    assert(delete_user(allUsers->user) == 0);
}

int main(void)
{
  User *ana = create_user("Ana");
  User *ben = create_user("Ben");
  User *cleo = create_user("Cleo");
  populate_brand_matrix("brands.txt");

  assert(create_user("Ana") == NULL);
  assert(create_user("") == NULL);
  assert(create_user(NULL) == NULL);
  assert(add_friend(ana, ana) == -1);
  assert(add_friend(ana, NULL) == -1);

  // Suggested friendships go both ways and stop when nobody is left.
  assert(add_suggested_friends(ana, 5) == 2);
  assert(in_friend_list(ben->friends, ana));
  assert(in_friend_list(cleo->friends, ana));

  // A user with no brands gets a suggestion too.
  assert(follow_suggested_brands(ben, 9) == MAT_SIZE);
  assert(follow_brand(ben, "missing") == -1);
  assert(unfollow_brand(ben, "brandTwo") == 0);
  assert(unfollow_brand(ben, "brandTwo") == -1);

  assert(get_degrees_of_connection(ben, cleo) == 2);
  assert(delete_user(ana) == 0);
  assert(ben->friends == NULL);
  assert(get_degrees_of_connection(ben, cleo) == -1);

  delete_everyone();
  printf("Passed all regression tests\n");
  return 0;
}
