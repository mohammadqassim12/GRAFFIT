/**
 * CSC A48 - Intro to Computer Science II, Summer 2021
 * 
 * Assignment 3 - Graffit
 * 
 * Graphs &
 * Recursion
 * Assignment
 * For
 * Freshmen
 * In
 * Toronto
 *
 * (I am so proud of that initialism.)
 * 
 * This is the program file where you will implement your solution for
 * Assignment 3. Please make sure you read through this file carefully
 * and that you understand what is provided and what you need to complete.
 * 
 * You will also need to have read the handout carefully. 
 * 
 * Parts where you have to implement functionality are clearly labeled TODO.
 * 
 * Be sure to test your work thoroughly, our testing will be extensive
 * and will check that your solution is *correct*, not only that it
 * provides functionality.
 * 
 * (c) 2020 William Song, Mustafa Quraish
 * (c) 2021 Charles Xu
 **/

#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_STR_LEN 1024

#ifndef MAT_SIZE
#define MAT_SIZE 3 // A small graph
#endif

typedef struct user_struct
{
  char name[MAX_STR_LEN];
  struct friend_node_struct *friends;
  struct brand_node_struct *brands;
  bool visited;
} User;

typedef struct friend_node_struct
{
  User *user;
  struct friend_node_struct *next;
} FriendNode;

typedef struct brand_node_struct
{
  char brand_name[MAX_STR_LEN];
  struct brand_node_struct *next;
} BrandNode;

FriendNode *allUsers = NULL;

int brand_adjacency_matrix[MAT_SIZE][MAT_SIZE];
char brand_names[MAT_SIZE][MAX_STR_LEN];

/**
 * Given the head to a FriendNode linked list, returns true if a
 * given user's name exists in the list. Returns false otherwise.
 */
bool in_friend_list(FriendNode *head, User *node)
{
  for (FriendNode *cur = head; cur != NULL; cur = cur->next)
  {
    if (strcmp(cur->user->name, node->name) == 0)
    {
      return true;
    }
  }
  return false;
}

/**
 * Given the head to a BrandNode linked list, returns true if a
 * given brand's name exists in the list. Returns false otherwise.
 */
bool in_brand_list(BrandNode *head, char *name)
{
  for (BrandNode *cur = head; cur != NULL; cur = cur->next)
  {
    if (strcmp(cur->brand_name, name) == 0)
    {
      return true;
    }
  }
  return false;
}

/**
 * Given the head to a FriendNode linked list, inserts a given user
 * into the linked list and returns the head of the new linked list.
 * The insertion is done in alphabetical order. If the user already
 * exists, no modifications are made and the list is returned as is.
 */
FriendNode *insert_into_friend_list(FriendNode *head, User *node)
{
  if (node == NULL)
    return head;

  if (in_friend_list(head, node))
  {
    printf("User already in list\n");
    return head;
  }

  FriendNode *fn = calloc(1, sizeof(FriendNode));
  fn->user = node;
  fn->next = NULL;

  if (head == NULL)
    return fn;

  if (strcmp(head->user->name, node->name) > 0)
  {
    fn->next = head;
    return fn;
  }

  FriendNode *cur;
  for (cur = head; cur->next != NULL && strcmp(cur->next->user->name, node->name) < 0;
       cur = cur->next)
    ;

  fn->next = cur->next;
  cur->next = fn;

  return head;
}

/**
 * Given the head to a BrandNode linked list, inserts a given brand into
 * the linked list and returns the head of the new linked list. The
 * insertion is done in alphabetical order. If the brand already exists,
 * no modifications are made and the list is returned as is.
 */
BrandNode *insert_into_brand_list(BrandNode *head, char *node)
{
  if (node == NULL)
    return head;

  if (in_brand_list(head, node))
  {
    printf("Brand already in list\n");
    return head;
  }

  BrandNode *fn = calloc(1, sizeof(BrandNode));
  strcpy(fn->brand_name, node);
  fn->next = NULL;

  if (head == NULL)
    return fn;

  if (strcmp(head->brand_name, node) > 0)
  {
    fn->next = head;
    return fn;
  }

  BrandNode *cur;
  for (cur = head; cur->next != NULL && strcmp(cur->next->brand_name, node) < 0;
       cur = cur->next)
    ;

  fn->next = cur->next;
  cur->next = fn;

  return head;
}

/**
 * Given the head to a FriendNode linked list, removes a given user from
 * the linked list and returns the head of the new linked list. If the user
 * does not exist, no modifications are made and the list is returned as is.
 */
FriendNode *delete_from_friend_list(FriendNode *head, User *node)
{
  if (node == NULL)
    return head;

  if (!in_friend_list(head, node))
  {
    printf("User not in list\n");
    return head;
  }

  if (strcmp(head->user->name, node->name) == 0)
  {
    FriendNode *temp = head->next;
    free(head);
    return temp;
  }

  FriendNode *cur;
  for (cur = head; strcmp(cur->next->user->name, node->name) != 0; cur = cur->next)
    ;

  FriendNode *temp = cur->next;
  cur->next = temp->next;
  free(temp);

  return head;
}

/**
 * Given the head to a BrandNode linked list, removes a given brand from
 * the linked list and returns the head of the new linked list. If the brand
 * does not exist, no modifications are made and the list is returned as is.
 */
BrandNode *delete_from_brand_list(BrandNode *head, char *node)
{
  if (node == NULL)
    return head;

  if (!in_brand_list(head, node))
  {
    printf("Brand not in list\n");
    return head;
  }

  if (strcmp(head->brand_name, node) == 0)
  {
    BrandNode *temp = head->next;
    free(head);
    return temp;
  }

  BrandNode *cur;
  for (cur = head; strcmp(cur->next->brand_name, node) != 0; cur = cur->next)
    ;

  BrandNode *temp = cur->next;
  cur->next = temp->next;
  free(temp);

  return head;
}

/**
 * Given a user, prints their name, friends, and liked brands.
 */
void print_user_data(User *user)
{
  printf("User name: %s\n", user->name);

  printf("Friends:\n");
  for (FriendNode *f = user->friends; f != NULL; f = f->next)
  {
    printf("   %s\n", f->user->name);
  }

  printf("Brands:\n");
  for (BrandNode *b = user->brands; b != NULL; b = b->next)
  {
    printf("   %s\n", b->brand_name);
  }
}

/**
 * Given a brand, returns the index of the brand inside the brand_names array.
 * If it doesn't exist in the array, return -1
 */
int get_brand_index(char *name)
{
  for (int i = 0; i < MAT_SIZE; i++)
  {
    if (strcmp(brand_names[i], name) == 0)
    {
      return i;
    }
  }

  printf("Brand '%s' not found\n", name);
  return -1; // Not found
}

/**
 * Given a brand, prints their name, index (inside the brand_names
 * array), and the names of other similar brands.
 */
void print_brand_data(char *brand_name)
{
  int idx = get_brand_index(brand_name);
  if (idx < 0)
  {
    printf("Brand '%s' not in the list.\n", brand_name);
    return;
  }

  printf("Brand name: %s\n", brand_name);
  printf("Brand idx: %d\n", idx);

  printf("Similar brands:\n");
  for (int i = 0; i < MAT_SIZE; i++)
  {
    if (brand_adjacency_matrix[idx][i] == 1 && strcmp(brand_names[i], "") != 0)
    {
      printf("   %s\n", brand_names[i]);
    }
  }
}

/**
 * Read from a given file and populate a the brand list and brand matrix.
 **/
void populate_brand_matrix(char *file_name)
{
  // Read the file
  char buff[MAX_STR_LEN];
  FILE *f = fopen(file_name, "r");
  if (f == NULL)
  {
    printf("Could not open %s\n", file_name);
    return;
  }
  fscanf(f, "%s", buff);
  char *line = buff;
  // Load up the brand_names matrix
  for (int i = 0; i < MAT_SIZE; i++)
  {
    if (i == MAT_SIZE - 1)
    {
      strcpy(brand_names[i], line);
      break;
    }
    int index = strchr(line, ',') - line;
    strncpy(brand_names[i], line, index);
    brand_names[i][index] = '\0';
    line = strchr(line, ',') + sizeof(char);
  }
  // Load up the brand_adjacency_matrix
  for (int x = 0; x < MAT_SIZE; x++)
  {
    fscanf(f, "%s", buff);
    for (int y = 0; y < MAT_SIZE; y++)
    {
      int value = (int)buff[y * 2];
      if (value == 48)
      {
        value = 0;
      }
      else
      {
        value = 1;
      }
      brand_adjacency_matrix[x][y] = value;
    }
  }
  fclose(f);
}

static bool is_registered(User *user)
{
  return user != NULL && user->name[0] != '\0' && in_friend_list(allUsers, user);
}

static bool are_friends(User *a, User *b)
{
  return in_friend_list(a->friends, b);
}

/**
 * Creates a user and adds them to the network. Returns NULL if the name is
 * empty, too long or already taken.
 */
User *create_user(char *name)
{
  if (name == NULL || name[0] == '\0' || strlen(name) >= MAX_STR_LEN)
    return NULL;

  User *user = calloc(1, sizeof(User));
  strcpy(user->name, name);
  if (in_friend_list(allUsers, user))
  {
    free(user);
    return NULL;
  }
  allUsers = insert_into_friend_list(allUsers, user);
  return user;
}

/**
 * Deletes a user along with their friendships. Returns 0, or -1 if the user
 * is not in the network.
 */
int delete_user(User *user)
{
  if (!is_registered(user))
    return -1;

  while (user->friends != NULL)
  {
    User *friend = user->friends->user;
    friend->friends = delete_from_friend_list(friend->friends, user);
    user->friends = delete_from_friend_list(user->friends, friend);
  }
  while (user->brands != NULL)
    user->brands = delete_from_brand_list(user->brands, user->brands->brand_name);

  allUsers = delete_from_friend_list(allUsers, user);
  free(user);
  return 0;
}

/**
 * Makes two users friends. Returns 0, or -1 if they are the same user, not in
 * the network or already friends.
 */
int add_friend(User *user, User *friend)
{
  if (!is_registered(user) || !is_registered(friend) || user == friend)
    return -1;
  if (are_friends(user, friend))
    return -1;

  user->friends = insert_into_friend_list(user->friends, friend);
  friend->friends = insert_into_friend_list(friend->friends, user);
  return 0;
}

/**
 * Ends a friendship. Returns 0, or -1 if the two users are not friends.
 */
int remove_friend(User *user, User *friend)
{
  if (!is_registered(user) || !is_registered(friend) || !are_friends(user, friend))
    return -1;

  user->friends = delete_from_friend_list(user->friends, friend);
  friend->friends = delete_from_friend_list(friend->friends, user);
  return 0;
}

/**
 * Makes a user follow a brand. Returns 0, or -1 if the brand does not exist or
 * is already followed.
 */
int follow_brand(User *user, char *brand_name)
{
  if (!is_registered(user) || brand_name == NULL || get_brand_index(brand_name) == -1)
    return -1;
  if (in_brand_list(user->brands, brand_name))
    return -1;

  user->brands = insert_into_brand_list(user->brands, brand_name);
  return 0;
}

/**
 * Makes a user unfollow a brand. Returns 0, or -1 if they do not follow it.
 */
int unfollow_brand(User *user, char *brand_name)
{
  if (!is_registered(user) || brand_name == NULL || !in_brand_list(user->brands, brand_name))
    return -1;

  user->brands = delete_from_brand_list(user->brands, brand_name);
  return 0;
}

/**
 * Returns the number of friends two users share.
 */
int get_mutual_friends(User *a, User *b)
{
  if (!is_registered(a) || !is_registered(b) || a == b)
    return 0;

  int count = 0;
  for (FriendNode *cur = a->friends; cur != NULL; cur = cur->next)
  {
    if (are_friends(b, cur->user))
      count++;
  }
  return count;
}

static FriendNode *append_friend_node(FriendNode *tail, User *user)
{
  FriendNode *node = calloc(1, sizeof(FriendNode));
  node->user = user;
  if (tail != NULL)
    tail->next = node;
  return node;
}

static void free_friend_nodes(FriendNode *head)
{
  while (head != NULL)
  {
    FriendNode *next = head->next;
    free(head);
    head = next;
  }
}

/**
 * Returns the number of friendships on the shortest path between two users,
 * or -1 if no path exists. This is a breadth-first search: the queue holds the
 * users of the current distance followed by those one step further away.
 */
int get_degrees_of_connection(User *a, User *b)
{
  if (!is_registered(a) || !is_registered(b))
    return -1;
  if (a == b)
    return 0;

  for (FriendNode *cur = allUsers; cur != NULL; cur = cur->next)
    cur->user->visited = false;
  a->visited = true;

  FriendNode *queue = append_friend_node(NULL, a);
  FriendNode *tail = queue;
  FriendNode *last_of_level = queue;
  int degree = 1;

  for (FriendNode *cur = queue; cur != NULL; cur = cur->next)
  {
    if (are_friends(cur->user, b))
    {
      free_friend_nodes(queue);
      return degree;
    }
    for (FriendNode *friend = cur->user->friends; friend != NULL; friend = friend->next)
    {
      if (friend->user->visited)
        continue;
      friend->user->visited = true;
      tail = append_friend_node(tail, friend->user);
    }
    if (cur == last_of_level)
    {
      last_of_level = tail;
      degree++;
    }
  }

  free_friend_nodes(queue);
  return -1;
}

static void set_similar_brands(char *brandNameA, char *brandNameB, int value)
{
  int a = get_brand_index(brandNameA);
  int b = get_brand_index(brandNameB);
  if (a == -1 || b == -1 || a == b)
    return;

  brand_adjacency_matrix[a][b] = value;
  brand_adjacency_matrix[b][a] = value;
}

/**
 * Marks two brands as similar.
 */
void connect_similar_brands(char *brandNameA, char *brandNameB)
{
  set_similar_brands(brandNameA, brandNameB, 1);
}

/**
 * Marks two brands as not similar.
 */
void remove_similar_brands(char *brandNameA, char *brandNameB)
{
  set_similar_brands(brandNameA, brandNameB, 0);
}

static int count_mutual_brands(User *a, User *b)
{
  int count = 0;
  for (BrandNode *cur = a->brands; cur != NULL; cur = cur->next)
  {
    if (in_brand_list(b->brands, cur->brand_name))
      count++;
  }
  return count;
}

/**
 * Returns the user who shares the most brands with the given user and is not
 * their friend yet. The name later in the alphabet wins a tie. Returns NULL if
 * everyone is a friend already.
 */
User *get_suggested_friend(User *user)
{
  if (!is_registered(user))
    return NULL;

  User *best = NULL;
  int best_count = 0;
  for (FriendNode *cur = allUsers; cur != NULL; cur = cur->next)
  {
    if (cur->user == user || are_friends(user, cur->user))
      continue;
    int count = count_mutual_brands(user, cur->user);
    // allUsers is sorted by name, so >= lets the later name win a tie.
    if (best == NULL || count >= best_count)
    {
      best = cur->user;
      best_count = count;
    }
  }
  return best;
}

/**
 * Befriends up to n suggested users. Returns how many were added.
 */
int add_suggested_friends(User *user, int n)
{
  int added = 0;
  while (added < n)
  {
    User *suggested = get_suggested_friend(user);
    if (suggested == NULL)
      break;
    add_friend(user, suggested);
    added++;
  }
  return added;
}

/**
 * Returns the index of the unfollowed brand that is similar to the most brands
 * the user follows, or -1. The name later in the alphabet wins a tie.
 */
int get_suggested_brand(User *user)
{
  int best = -1;
  int best_count = 0;
  for (int i = 0; i < MAT_SIZE; i++)
  {
    if (brand_names[i][0] == '\0' || in_brand_list(user->brands, brand_names[i]))
      continue;

    int count = 0;
    for (BrandNode *cur = user->brands; cur != NULL; cur = cur->next)
      count += brand_adjacency_matrix[i][get_brand_index(cur->brand_name)];

    bool wins_tie = best != -1 && count == best_count && strcmp(brand_names[i], brand_names[best]) > 0;
    if (best == -1 || count > best_count || wins_tie)
    {
      best = i;
      best_count = count;
    }
  }
  return best;
}

/**
 * Follows up to n suggested brands. Returns how many were followed.
 */
int follow_suggested_brands(User *user, int n)
{
  if (!is_registered(user))
    return 0;

  int followed = 0;
  while (followed < n)
  {
    int suggested = get_suggested_brand(user);
    if (suggested == -1)
      break;
    follow_brand(user, brand_names[suggested]);
    followed++;
  }
  return followed;
}
