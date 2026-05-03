#include "Note.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

void showMenu() {
  cout << "\n--- МЕНЮ ---\n";
  cout << "1. Додати запис\n";
  cout << "2. Видалити запис (за прізвищем)\n";
  cout << "3. Переглянути всі записи\n";
  cout << "4. Сортувати за алфавітом\n";
  cout << "5. Пошук за місяцем народження\n";
  cout << "6. Зберегти у файл\n";
  cout << "7. Завантажити з файлу\n";
  cout << "0. Вихід\n";
}

int getValidatedInt(string message) {
  int value;
  while (true) {
    cout << message;
    if (cin >> value)
      return value;
    cout << "Помилка! Введіть число.\n";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
  }
}

Note inputNote() {
  Note n;
  cout << "Прізвище: ";
  cin >> n.lastName;
  cout << "Ім'я: ";
  cin >> n.firstName;
  cout << "Телефон: ";
  cin >> n.phone;
  n.birthday.day = getValidatedInt("День народження: ");
  n.birthday.month = getValidatedInt("Місяць народження: ");
  n.birthday.year = getValidatedInt("Рік народження: ");
  return n;
}

void addNode(Node *&head, Note data) {
  Node *newNode = new Node{data, nullptr};
  if (!head) {
    head = newNode;
  } else {
    Node *temp = head;
    while (temp->next)
      temp = temp->next;
    temp->next = newNode;
  }
}

void deleteNode(Node *&head, string lastName) {
  Node *temp = head;
  Node *prev = nullptr;
  while (temp && temp->data.lastName != lastName) {
    prev = temp;
    temp = temp->next;
  }
  if (!temp) {
    cout << "Запис не знайдено.\n";
    return;
  }
  if (!prev)
    head = temp->next;
  else
    prev->next = temp->next;
  delete temp;
  cout << "Запис видалено.\n";
}

void printList(Node *head) {
  if (!head) {
    cout << "Список порожній.\n";
    return;
  }
  while (head) {
    cout << head->data.lastName << " " << head->data.firstName
         << " | Тел: " << head->data.phone
         << " | Дата: " << head->data.birthday.day << "."
         << head->data.birthday.month << "." << head->data.birthday.year
         << endl;
    head = head->next;
  }
}

void sortByLastName(Node *&head) {
  if (!head || !head->next)
    return;
  for (Node *i = head; i->next != nullptr; i = i->next) {
    for (Node *j = i->next; j != nullptr; j = j->next) {
      if (i->data.lastName > j->data.lastName) {
        swap(i->data, j->data);
      }
    }
  }
}

void findByMonth(Node *head, int month) {
  bool found = false;
  while (head) {
    if (head->data.birthday.month == month) {
      cout << head->data.lastName << " " << head->data.firstName << endl;
      found = true;
    }
    head = head->next;
  }
  if (!found)
    cout << "Людей, що народилися в цьому місяці, не знайдено.\n";
}

void saveToFile(Node *head, string filename) {
  ofstream out(filename);
  if (!out) {
    cout << "Помилка відкриття файлу!\n";
    return;
  }
  while (head) {
    out << head->data.lastName << " " << head->data.firstName << " "
        << head->data.phone << " " << head->data.birthday.day << " "
        << head->data.birthday.month << " " << head->data.birthday.year << endl;
    head = head->next;
  }
  out.close();
  cout << "Дані збережено.\n";
}

void loadFromFile(Node *&head, string filename) {
  ifstream in(filename);
  if (!in) {
    cout << "Файл не знайдено!\n";
    return;
  }
  clearList(head);
  Note n;
  while (in >> n.lastName >> n.firstName >> n.phone >> n.birthday.day >>
         n.birthday.month >> n.birthday.year) {
    addNode(head, n);
  }
  in.close();
  cout << "Дані завантажено.\n";
}

void clearList(Node *&head) {
  while (head) {
    Node *temp = head;
    head = head->next;
    delete temp;
  }
}