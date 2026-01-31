#include <algorithm>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <random>
#include <vector>

const int MAX_ENTITIES = 43;
const int MAX_ROOM_SIZE = 4;

using namespace std;

struct Card {
  int value;
  char symbol;

  int toInt(Card card) const {
    if (card.symbol == 'X') {
      return card.value - 2;
    } else if (card.symbol == 'M') {
      return card.value + 11;
    } else if (card.symbol == '+') {
      return card.value + 24;
    } else if (card.symbol == '/') {
      return card.value + 33;
    }
    return -1;
  }
  static Card fromInt(int value) {
    if (value >= 0 && value <= 12) {
      return Card{value + 2, 'X'};
    } else if (value >= 13 && value <= 25) {
      return Card{value - 11, 'M'};
    } else if (value >= 26 && value <= 34) {
      return Card{value - 24, '+'};
    } else if (value >= 35 && value <= 43) {
      return Card{value - 33, '/'};
    }
    return Card{-1, '0'};
  }
};

vector<int> CreateShuffledDungeon() {
  vector<int> deck(MAX_ENTITIES);
  for (int i = 0; i < MAX_ENTITIES; i++) {
    deck[i] = i;
  }

  random_device rd;
  mt19937 gen(rd());

  shuffle(deck.begin(), deck.end(), gen);

  return deck;
}

void DrawCard(Card card) {
  int cardValue = card.value;
  char symbol = card.symbol;
  if (cardValue >= 10) {
    cout << " _______\n";
    cout << "|" << cardValue << "     |\n";
    cout << "|       |\n";
    cout << "|   " << symbol << "   |\n";
    cout << "|       |\n";
    cout << "|     " << cardValue << "|\n";
    cout << " -------\n";
    return;
  }
  cout << " _______\n";
  cout << "|" << cardValue << "      |\n";
  cout << "|       |\n";
  cout << "|   " << symbol << "   |\n";
  cout << "|       |\n";
  cout << "|      " << cardValue << "|\n";
  cout << " -------\n";
}

void removeFrmDungeon(vector<int> *dungeon, vector<int> *room,
                      int no_of_refills) {
  if (dungeon->size() == 0) {
    cout << "Dungeon is empty";
    return;
  }
  move(dungeon->begin(), dungeon->begin() + no_of_refills,
       back_inserter(*room));
  dungeon->erase(dungeon->begin(), dungeon->begin() + no_of_refills);
}

void removeFrmRoom(vector<int> *room, int pos) {
  room->erase(room->begin() + pos);
}

void addToDungeon(vector<int> *dungeon, vector<int> *room) {
  if (room->size() == 0) {
    cout << "Room is empty";
  }
  move(room->begin(), room->begin() + room->size(), back_inserter(*dungeon));
  room->erase(room->begin(), room->begin() + room->size());
}

void AddToPlayersHealth(int *health, int value) {
  *health += value;
  if (*health > 20) {
    *health = 20;
  }
}

void ReplaceWeapon(int *weapon, int damage) { *weapon = damage; }

void changePlayerState(int *health, int *weapon, int *highestMonster,
                       Card card) {
  if (card.symbol == '+') {
    AddToPlayersHealth(health, card.value);
  }
  if (card.symbol == '/') {
    ReplaceWeapon(weapon, card.value);
    *highestMonster = 14;
  }
  if (card.symbol == 'M' || card.symbol == 'X') {
    char answer = 'n';
    if (*weapon > 0 && card.value <= *highestMonster) {
      cout << "You want to fight the monster with weapon, currently ("
           << *weapon << ") and the highest monster you can slay is ("
           << (*highestMonster) << ") (y/n)\n";
      cin >> answer;
    }
    if (answer == 'y') {
      *highestMonster = card.value;
      if (card.value > *weapon) {
        *health -= abs(*weapon - card.value);
      }
    } else {
      *health -= card.value;
    }
  }
}

int main(int argc, char *argv[]) {
  vector<int> dungeon = CreateShuffledDungeon();
  vector<int> room;
  int health = 20;
  int weapon = 0;
  int highestMonster = 14;
  bool canRun = true;

  while (health > 0) {

    if (room.size() <= 1) {
      removeFrmDungeon(&dungeon, &room, MAX_ROOM_SIZE - room.size());
    }

    for (int i = 0; i < room.size(); i++) {
      DrawCard(Card::fromInt(room[i]));
    }
    int i = 0;

    // Display Information
    cout << "Cards: " << dungeon.size() << "/" << MAX_ENTITIES << '\n';
    cout << "Weapon: " << weapon << '\n';
    if (weapon > 0) {
      cout << "Highest Monster You Can Slay: " << highestMonster << '\n';
    }
    cout << "Health: " << health << "/20" << '\n';
    if (canRun) {
      cout << "If you want to run, press " << room.size() + 1 << '\n';
    }
    cout << "Choose a card ";
    for (int i = 0; i < room.size(); i++) {
      cout << (i + 1) << " ";
    }
    cout << '\n';
    cin >> i;

    if (i == room.size() + 1) {
      if (canRun) {
        canRun = false;
        addToDungeon(&dungeon, &room);
        removeFrmDungeon(&dungeon, &room, 4);
      } else {
        cout << "You can't run\n";
      }
      continue;
    } else {
      canRun = true;
    }

    Card cardChoosen = Card::fromInt(room[i - 1]);
    removeFrmRoom(&room, i - 1);
    changePlayerState(&health, &weapon, &highestMonster, cardChoosen);
  }
}