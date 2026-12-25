#include "graffit.c"

static void show_degrees(User *a, User *b)
{
  printf("%s to %s: %d step(s)\n", a->name, b->name, get_degrees_of_connection(a, b));
}

int main(void)
{
  User *amara = create_user("Amara");
  User *ben = create_user("Ben");
  User *chloe = create_user("Chloe");
  User *dev = create_user("Dev");
  populate_brand_matrix("brands.txt");

  add_friend(amara, ben);
  add_friend(ben, chloe);
  add_friend(chloe, dev);
  follow_brand(amara, "brandZero");
  follow_brand(dev, "brandZero");
  follow_brand(dev, "brandTwo");

  show_degrees(amara, ben);
  show_degrees(amara, dev);
  printf("Friends Amara and Chloe share: %d\n", get_mutual_friends(amara, chloe));
  printf("Suggested friend for Amara: %s\n", get_suggested_friend(amara)->name);
  printf("Suggested brand for Amara: %s\n\n", brand_names[get_suggested_brand(amara)]);

  add_suggested_friends(amara, 1);
  follow_suggested_brands(amara, 1);
  print_user_data(amara);
  show_degrees(amara, dev);

  while (allUsers != NULL)
    delete_user(allUsers->user);
  return 0;
}
