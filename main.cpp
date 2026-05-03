#include "Note.h"
#include <iostream>
#include <string>

using namespace std;

int main() {
  Node *listHead = nullptr;
  int choice;
  string filename;

  do {
    showMenu();
    choice = getValidatedInt("Ваш вибір: ");

    switch (choice) {
    case 1:
      addNode(listHead, inputNote());
      break;
    case 2: {
      string ln;
      cout << "Введіть прізвище для видалення: ";
      cin >> ln;
      deleteNode(listHead, ln);
      break;
    }
    case 3:
      printList(listHead);
      break;
    case 4:
      sortByLastName(listHead);
      cout << "Список впорядковано.\n";
      break;
    case 5: {
      int m = getValidatedInt("Введіть номер місяця (1-12): ");
      findByMonth(listHead, m);
      break;
    }
    case 6:
      cout << "Введіть ім'я файлу для збереження: ";
      cin >> filename;
      saveToFile(listHead, filename);
      break;
    case 7:
      cout << "Введіть ім'я файлу для завантаження: ";
      cin >> filename;
      loadFromFile(listHead, filename);
      break;
    case 0:
      clearList(listHead);
      cout << "Вихід...\n";
      break;
    default:
      cout << "Помилка: невірний пункт меню.\n";
    }
  } while (choice != 0);

  return 0;
}