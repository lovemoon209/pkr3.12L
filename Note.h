#ifndef NOTE_H
#define NOTE_H
#include <string>

struct Date {
  int day;
  int month;
  int year;
};

struct Note {
  std::string lastName;
  std::string firstName;
  std::string phone;
  Date birthday;
};

struct Node {
  Note data;
  Node *next;
};

void showMenu();
int getValidatedInt(std::string message);
Note inputNote();
void addNode(Node *&head, Note data);
void deleteNode(Node *&head, std::string lastName);
void printList(Node *head);
void sortByLastName(Node *&head);
void findByMonth(Node *head, int month);
void saveToFile(Node *head, std::string filename);
void loadFromFile(Node *&head, std::string filename);
void clearList(Node *&head);

#endif