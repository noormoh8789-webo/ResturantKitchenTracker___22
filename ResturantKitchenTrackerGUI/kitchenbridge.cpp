#include "kitchenbridge.h"
#include <sstream>

// Compile the terminal program unchanged; its main() is renamed so the GUI's main() is used.
#define main kitchenTerminalMain
#include "../ResturantKitchenTracker/Resturantkitchentracker.cpp"
#undef main

std::string runChoice(int choice, const std::string &input)
{
    std::istringstream in(input);
    std::ostringstream out;
    std::streambuf *oldIn = std::cin.rdbuf(in.rdbuf());
    std::streambuf *oldOut = std::cout.rdbuf(out.rdbuf());
    std::cin.clear();
    inputclosed = false;

    // Same mapping as the switch in the terminal main()
    switch (choice) {
    case 1: addMenuitem(); break;
    case 2: displayMenuItems(); break;
    case 3: searchItembyID(); break;
    case 4: updateMenuItem(); break;
    case 5: deleteMenuItem(); break;
    case 6: placeNewOrder(); break;
    case 7: displayWaitingTicket(); break;
    case 8: shownextorder(); break;
    case 9: completeNextOrder(); break;
    case 10: cancleWaitingOrder(); break;
    case 11: displayCompletedOrders(); break;
    case 12: showLatestCompletedOrder(); break;
    case 13: removeLatestCompletedOrder(); break;
    case 14: searchTicketById(); break;
    case 15:
        cout << "\n--- BST Inorder Traversal ---\n";
        inorderTicket(ticketRoot);
        break;
    case 16:
        cout << "\n--- BST Preorder Traversal ---\n";
        preorderTicket(ticketRoot);
        break;
    case 17: showCounts(); break;
    }

    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    std::cin.clear();
    inputclosed = false;
    return out.str();
}

int menuCount() { return MenuSize(); }
int waitingCount() { return queueSize(); }
int completedCount() { return StackSize(); }
int bstCount() { return treeSize(ticketRoot); }
