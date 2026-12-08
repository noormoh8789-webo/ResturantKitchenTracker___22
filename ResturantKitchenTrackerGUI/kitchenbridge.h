#ifndef KITCHENBRIDGE_H
#define KITCHENBRIDGE_H

#include <string>

// Runs one terminal menu choice (1-17) with `input` as the typed lines, returns what it printed.
std::string runChoice(int choice, const std::string &input);

int menuCount();
int waitingCount();
int completedCount();
int bstCount();

#endif // KITCHENBRIDGE_H
