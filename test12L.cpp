#include "Note.h"
#include <cstdio> // для remove()
#include <fstream>
#include <gtest/gtest.h>
#include <string>

using namespace std; // Додаємо це, щоб працював тип 'string'

// Тест додавання елементів у список
TEST(NoteListTest, AddNodeTest) {
  Node *head = nullptr;
  Note n1 = {"Shevchenko", "Taras", "1234567", {9, 3, 1814}};
  Note n2 = {"Ukrainka", "Lesya", "7654321", {25, 2, 1871}};

  addNode(head, n1);
  addNode(head, n2);

  ASSERT_NE(head, nullptr);
  EXPECT_EQ(head->data.lastName, "Shevchenko");
  ASSERT_NE(head->next, nullptr);
  EXPECT_EQ(head->next->data.lastName, "Ukrainka");

  clearList(head);
}

// Тест видалення елемента
TEST(NoteListTest, DeleteNodeTest) {
  Node *head = nullptr;
  addNode(head, {"A", "A", "1", {1, 1, 2000}});
  addNode(head, {"B", "B", "2", {2, 2, 2000}});

  deleteNode(head, "A");

  ASSERT_NE(head, nullptr);
  EXPECT_EQ(head->data.lastName, "B");
  EXPECT_EQ(head->next, nullptr);

  clearList(head);
}

// Тест сортування за прізвищем
TEST(NoteListTest, SortTest) {
  Node *head = nullptr;
  addNode(head, {"Zaporozhets", "Ivan", "1", {1, 1, 1990}});
  addNode(head, {"Abramov", "Oleg", "2", {2, 2, 1990}});

  sortByLastName(head);

  EXPECT_EQ(head->data.lastName, "Abramov");
  EXPECT_EQ(head->next->data.lastName, "Zaporozhets");

  clearList(head);
}

// Тест збереження та завантаження
TEST(NoteFileTest, SaveLoadTest) {
  Node *head = nullptr;
  Note original = {"Testov", "Test", "000", {10, 10, 2010}};
  addNode(head, original);

  string filename = "test_data.txt";
  saveToFile(head, filename);

  Node *newHead = nullptr;
  loadFromFile(newHead, filename);

  ASSERT_NE(newHead, nullptr);
  EXPECT_EQ(newHead->data.lastName, "Testov");

  clearList(head);
  clearList(newHead);
  std::remove(filename.c_str());
}