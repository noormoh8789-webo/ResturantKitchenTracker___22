#include<iostream>
#include<string>
#include<iomanip>
using namespace std;
struct Ticket {
	int ticketID;
	int itemID;
	string itemName;
	int quantity;
	double totalPrice;
	bool completed;
};
struct MenuNode {
	int itemID;
	string itemName;
	double itemPrice;
	MenuNode* next;
};
struct BSTNode {
	Ticket data;
	BSTNode* left;
	BSTNode* right;
};
BSTNode* ticketRoot = NULL;
void printTicket(Ticket ticket);
Ticket stack[100];
int top = -1;
int n = 100;
bool isEmpty() {
	return top == -1;
}
bool isFull() {
	return top == n - 1;
}
int StackSize() {
	return top + 1;
}
void PuchCompletedOrders(Ticket ticket) {
	if (isFull()) {
		return;
	}
	else {
		top++;
		stack[top] = ticket;
	}
}
bool popCompletedOrders(Ticket& ticket) {
	if (isEmpty()) {
		return false;
	}
	else {
		ticket = stack[top];
		top--;
		return true;
	}
}
bool peekCompletedOrders(Ticket& ticket) {
	if (isEmpty()) {
		return false;
	}
	else {
		ticket = stack[top];
		return true;
	}
}
void displayCompletedOrders() {
	cout << "\n--- Recent Completed Orders (Stack: Newest First) ---\n";
	if (isEmpty()) {
		cout << "There are no completed orders in the history.\n";
	}
	else {
		for (int i = top;i >= 0;i--) {
			cout << "Ticket ID: " << stack[i].ticketID
				<< " | Item: " << stack[i].itemName
				<< " | Quantity: " << stack[i].quantity
				<< " | Total: " << fixed << setprecision(2) << stack[i].totalPrice << "\n";
		}
		cout << "Completed order history count: " << StackSize() << "\n";
	}
}
const int queueCapacity = 100;
Ticket queueArr[queueCapacity];
int front = -1;
int rear = -1;
bool isEmptyqueue() {
	if (front == -1 || front > rear) {
		return true;
	}
	else {
		return false;
	}
}
bool isFullqueue() {
	if (rear == queueCapacity - 1) {
		return true;
	}
	else {
		return false;
	}
}
int queueSize() {
	if (isEmptyqueue()) {
		return 0;
	}
	else {
		return(rear - front + 1);
	}
}
bool enqueue(Ticket ticket) {
	if (isFullqueue()) {
		return false;
	}
	else {
		if (front == -1) {
			front = 0;
		}
		rear++;
		queueArr[rear] = ticket;
		return true;
	}
}
bool dequeue(Ticket& ticket) {
	if (isEmptyqueue()) {
		return false;
	}
	else {
		ticket = queueArr[front];
		front++;
	}
	if (front > rear) {
		front = rear = -1;

	}
	return true;
}
bool peekqueue(Ticket& ticket) {
	if (isEmptyqueue()) {
		return false;
	}
	else {
		ticket = queueArr[front];
		return true;
	}
}
bool getRear(Ticket& ticket) {
	if (isEmptyqueue()) {
		return false;
	}
	else {
		ticket = queueArr[rear];
		return true;
	}
}
bool removeWaitingTicket(int ticketID) {
	if (isEmptyqueue()) {
		return false;
	}
	int i = front;
	while (i <= rear && queueArr[i].ticketID != ticketID) {
		i++;
	}
	if (i > rear) {
		return false;
	}
	for (int j = i;j < rear;j++) {
		queueArr[j] = queueArr[j + 1];
	}
	rear--;

	if (front > rear) {
		front = -1;
		rear = -1;
	}
	return true;
}
void displayWaitingTicket() {
	cout << "\n--- Waiting Orders (Queue: First In, First Out) ---\n";
	if (isEmptyqueue()) {
		cout << "There are no waiting orders. \n";
		return;
	}
	for (int i = front;i <= rear;i++) {
		cout << "Ticket ID: " << queueArr[i].ticketID
			<< " | Item: " << queueArr[i].itemName
			<< " | Quantity: " << queueArr[i].quantity
			<< " | Total: " << fixed << setprecision(2) << queueArr[i].totalPrice << "\n";
	}
	cout << "Waiting order count: " << queueSize() << "\n";
}
MenuNode* menuHead = NULL;
int MenuSize() {
	int count = 0;
	MenuNode* temp = menuHead;
	while (temp != NULL) {
		count++;
		temp = temp->next;
	}
	return count;
}
MenuNode* searchMenuItem(int itemID) {
	MenuNode* temp = menuHead;
	while (temp != NULL) {
		if (temp->itemID == itemID) {
			return temp;
		}
		temp = temp->next;
	}
	return NULL;
}
bool itemUsedinTickets(BSTNode* root, int itemID) {
	if (root == NULL) {
		return false;
	}
	if (root->data.itemID == itemID) {
		return true;
	}
	return itemUsedinTickets(root->left, itemID) || itemUsedinTickets(root->right, itemID);
}
bool inputclosed = false;
int readInt(string m) {
	int val;
	while (true) {
		cout << m;
		if (cin >> val) {
			cin.ignore(10000, '\n');
			return val;
		}
		if (cin.eof()) {
			inputclosed = true;
			return 0;
		}
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Invalid input. Enter a whole number. \n";
	}
}
double readDouble(string m) {
	double val;
	while (true) {
		cout << m;
		if (cin >> val) {
			cin.ignore(10000, '\n');
			return val;
		}
		if (cin.eof()) {
			inputclosed = true;
			return 0.0;
		}
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Invalid input. Enter a number.\n";
	}
}
string readLine(string m) {
	string val;
	while (true) {
		cout << m;
		if (!getline(cin, val)) {
			inputclosed = true;
			return " ";
		}
		if (val.find_first_not_of(" \t") != string::npos) {
			return val;
		}
		cout << "This field cannot be empty. \n";
	}
}
void addMenuitem() {
	cout << "\n--- Add Menu Item ---\n";
	int itemID = readInt("Enter Item ID: ");
	if (inputclosed)return;
	if (itemID <= 0) {
		cout << "Item ID must be positive \n";
		return;
	}
	if (searchMenuItem(itemID) != NULL) {
		cout << "This Item ID already exists. \n";
		return;
	}
	string itemName = readLine("Enter Item Name: ");
	if (inputclosed)return;

	double itemPrice = readDouble("Enter Item Price: ");
	if (inputclosed)return;

	if (itemPrice < 0) {
		cout << "Price cannot be negative.\n";
		return;
	}

	MenuNode* newNode = new MenuNode;
	newNode->itemID = itemID;
	newNode->itemName = itemName;
	newNode->itemPrice = itemPrice;
	newNode->next = NULL;
	if (menuHead == NULL) {
		menuHead = newNode;
	}
	else {
		MenuNode* temp = menuHead;
		while (temp->next != NULL) {
			temp = temp->next;
		}
		temp->next = newNode;
	}
	cout << "Menu item added successfully. \n";
}
void displayMenuItems() {
	cout << "\n--- Restaurant Menu ---\n";
	if (menuHead == NULL) {
		cout << "The menu is empty. \n";
		return;
	}
	MenuNode* temp = menuHead;
	cout << left << setw(12) << "Item ID"
		<< setw(25) << "Item Name"
		<< right << setw(12) << "Price" << "\n";
	cout << "--------------------------------------------------\n";
	while (temp != NULL) {
		cout << left << setw(12) << temp->itemID
			<< setw(25) << temp->itemName
			<< right << setw(12) << fixed << setprecision(2) << temp->itemPrice << "\n";
		temp = temp->next;
	}
	cout << "Number of menu items: " << MenuSize() << "\n";
}
void searchItembyID() {
	cout << "\n--- Search Menu Item (Linear Search) ---\n";

	int itemID = readInt("Enter Item ID: ");
	if (inputclosed)return;

	MenuNode* found = searchMenuItem(itemID);
	if (found == NULL) {
		cout << "Menu item was not found.\n";
	}
	else {
		cout << "Item ID: " << found->itemID << "\n";
		cout << "Name: " << found->itemName << "\n";
		cout << "Price: " << fixed << setprecision(2) << found->itemPrice << "\n";
	}
}
void updateMenuItem() {
	cout << "\n--- Update Menu Item ---\n";
	int itemID = readInt("Enter Item ID: ");
	if (inputclosed)return;
	MenuNode* found = searchMenuItem(itemID);
	if (found == NULL) {
		cout << "Menu item was not found.\n";
		return;
	}
	string newName = readLine("Enter the new item name: ");
	if (inputclosed)return;

	double newPrice = readDouble("Enter the new price: ");
	if (inputclosed)return;

	if (newPrice < 0) {
		cout << "Price cannot be negative. No changes were made. \n";
		return;
	}
	found->itemName = newName;
	found->itemPrice = newPrice;

	cout << "Menu item updated. New orders will use the new name and price.\n";
}
void deleteMenuItem() {
	cout << "\n--- Delete Menu Item ---\n";
	int itemID = readInt("Enter Item ID: ");
	if (inputclosed)return;

	if (menuHead == NULL) {
		cout << "The menu is empty.\n";
		return;
	}
	if (itemUsedinTickets(ticketRoot, itemID)) {
		cout << "This item is used by a saved ticket and cannot be deleted.\n";
		return;
	}
	MenuNode* temp = menuHead;
	MenuNode* previous = NULL;

	while (temp != NULL && temp->itemID != itemID) {
		previous = temp;
		temp = temp->next;
	}
	if (temp == NULL) {
		cout << "Menu item was not found.\n";
		return;
	}
	if (previous == NULL) {
		menuHead = temp->next;
	}
	else {
		previous->next = temp->next;
	}
	delete temp;
	cout << "Menu item deleted successfully.\n";
}
BSTNode* searchTicket(BSTNode* root, int ticketID) {
	if (root == NULL || root->data.ticketID == ticketID) {
		return root;
	}
	if (ticketID < root->data.ticketID) {
		return searchTicket(root->left, ticketID);
	}
	return searchTicket(root->right, ticketID);
}
BSTNode* enterTicket(BSTNode* root, Ticket ticket) {
	if (root == NULL) {
		BSTNode* newNode = new BSTNode;
		newNode->data = ticket;
		newNode->left = NULL;
		newNode->right = NULL;
		return newNode;
	}
	if (ticket.ticketID < root->data.ticketID) {
		root->left = enterTicket(root->left, ticket);
	}
	else if (ticket.ticketID > root->data.ticketID) {
		root->right = enterTicket(root->right, ticket);
	}
	return root;
}
BSTNode* findsmallest(BSTNode* root) {
	BSTNode* temp = root;

	while (temp != NULL && temp->left != NULL) {
		temp = temp->left;
	}
	return temp;
}
BSTNode* deleteTicket(BSTNode* root, int ticketID) {
	if (root == NULL) {
		return root;
	}
	if (ticketID < root->data.ticketID) {
		root->left = deleteTicket(root->left, ticketID);
	}
	else if (ticketID > root->data.ticketID) {
		root->right = deleteTicket(root->right, ticketID);
	}
	else {
		if (root->left == NULL) {
			BSTNode* temp = root->right;
			delete root;
			return temp;
		}
		if (root->right == NULL) {
			BSTNode* temp = root->left;
			delete root;
			return temp;
		}
		BSTNode* temp = findsmallest(root->right);
		root->data = temp->data;
		root->right = deleteTicket(root->right, temp->data.ticketID);
	}
	return root;
}
int treeSize(BSTNode* root) {
	if (root == NULL) {
		return 0;
	}
	return 1 + treeSize(root->left) + treeSize(root->right);
}
void inorderTicket(BSTNode* root) {
	if (root == NULL) {
		return;
	}
	inorderTicket(root->left);
	cout << "Ticket ID: " << root->data.ticketID
		<< " | Item: " << root->data.itemName
		<< " | Status: " << (root->data.completed ? "Completed" : "Waiting")
		<< "\n";

	inorderTicket(root->right);
}
void preorderTicket(BSTNode* root) {
	if (root == NULL) {
		return;
	}
	cout << "Ticket ID: " << root->data.ticketID
		<< " | Item: " << root->data.itemName
		<< " | Status: " << (root->data.completed ? "Completed" : "Waiting")
		<< "\n";

	preorderTicket(root->left);
	preorderTicket(root->right);
}
void completeNextOrder() {
	cout << "\n--- Complete Next Order ---\n";
	if (isEmptyqueue()) {
		cout << "The Queue is empty. There is no order to complete.\n";
		return;
	}
	if (isFull()) {
		cout << "The Stack is Full. Cannot complete another order.\n";
		return;
	}
	Ticket ticket;

	if (!dequeue(ticket)) {
		cout << "The Queue is empty. There is no order to complete.\n";
		return;
	}
	ticket.completed = true;

	BSTNode* found = searchTicket(ticketRoot, ticket.ticketID);
	if (found != NULL) {
		found->data.completed = true;
	}
	PuchCompletedOrders(ticket);
	cout << "Order completed, removed from the Queue and pushed onto the Stack.\n";
	printTicket(ticket);
}
void printTicket(Ticket ticket) {
	cout << "\nTicket ID: " << ticket.ticketID << "\n";
	cout << "Item ID: " << ticket.itemID << "\n";
	cout << "Item Name: " << ticket.itemName << "\n";
	cout << "Quantity: " << ticket.quantity << "\n";
	cout << "Total Price: " << fixed << setprecision(2) << ticket.totalPrice << "\n";
	cout << "Status: " << (ticket.completed ? "Completed" : "Waiting") << "\n";
}
void placeNewOrder() {
	cout << "\n--- Place New Order ---\n";
	if (menuHead == NULL) {
		cout << "The menu is empty. Add menu items first.\n";
		return;
	}
	displayMenuItems();
	if (isFullqueue()) {
		cout << "The Queue is full. Cannot add another order.\n";
		return;
	}
	int ticketID = readInt("Enter Ticket ID: ");
	if (inputclosed)return;
	if (ticketID <= 0) {
		cout << "Ticket ID must be positive.\n";
		return;
	}
	if (searchTicket(ticketRoot, ticketID) != NULL) {
		cout << "This Ticket ID already exists.\n";
		return;
	}
	int itemID = readInt("Enter Menu Item ID: ");
	if (inputclosed)return;
	MenuNode* item = searchMenuItem(itemID);
	if (item == NULL) {
		cout << "Menu item was not found.\n";
		return;
	}
	int quantity = readInt("Enter Quantity: ");
	if (inputclosed)return;

	if (quantity <= 0) {
		cout << "Quantity must be positive.\n";
		return;
	}
	Ticket ticket;
	ticket.ticketID = ticketID;
	ticket.itemID = item->itemID;
	ticket.itemName = item->itemName;
	ticket.quantity = quantity;
	ticket.totalPrice = item->itemPrice * quantity;
	ticket.completed = false;

	if (enqueue(ticket)) {
		ticketRoot = enterTicket(ticketRoot, ticket);

		cout << "Order added to the Queue and saved in the BST.\n";
		printTicket(ticket);
	}
}
void shownextorder() {
	cout << "\n--- Next Waiting Order ---\n";
	Ticket ticket;
	if (!peekqueue(ticket)) {
		cout << "The Queue is empty.\n";
		return;
	}

	cout << "Next order to prepare:\n";
	printTicket(ticket);
}
void cancleWaitingOrder() {
	cout << "\n--- Cancel Waiting Order ---\n";
	int ticketID = readInt("Enter Ticket ID to cancel: ");
	if (inputclosed)return;

	BSTNode* found = searchTicket(ticketRoot, ticketID);

	if (found == NULL) {
		cout << "Ticket was not found.\n";
		return;
	}
	if (found->data.completed) {
		cout << "This order is already completed and cannot be cancelled.\n";
		return;
	}
	if (!removeWaitingTicket(ticketID)) {
		cout << "The ticket is not in the waiting Queue.\n";
		return;
	}
	ticketRoot = deleteTicket(ticketRoot, ticketID);

	cout << "Waiting order cancelled and removed from the Queue and BST.\n";
}
void searchTicketById() {
	cout << "\n--- Search Ticket in BST ---\n";

	int ticketID = readInt("Enter Ticket ID: ");
	if (inputclosed)return;

	BSTNode* found = searchTicket(ticketRoot, ticketID);

	if (found == NULL) {
		cout << "Ticket was not found.\n";
		return;
	}
	printTicket(found->data);
}
void showCounts() {
	cout << "\n--- Current Counts ---\n";

	cout << "Menu items count: " << MenuSize() << "\n";
	cout << "Waiting order count: " << queueSize() << "\n";
	cout << "Completed order history count: " << StackSize() << "\n";
	cout << "Total ticket in BST: " << treeSize(ticketRoot) << "\n";

	cout << "\n--- Empty States ---\n";

	cout << "Menu: " << (menuHead == NULL ? "Empty" : "Not Empty") << "\n";
	cout << "Queue: " << (isEmptyqueue() ? "Empty" : "Not Empty") << "\n";
	cout << "Stack: " << (isEmpty() ? "Empty" : "Not Empty") << "\n";
	cout << "BST: " << (ticketRoot == NULL ? "Empty" : "Not Empty") << "\n";
}
void displaymenu() {
	cout << "\n============================================\n";
	cout << "         RESTAURANT KITCHEN TRACKER\n";
	cout << "============================================\n";
	cout << "1. Add Menu Item (Linked List)\n";
	cout << "2. Display Menu Items\n";
	cout << "3. Search Menu Item (linear Search)\n";
	cout << "4. Update Menu Item\n";
	cout << "5. Delete Menu Item\n";
	cout << "6. Place New Order (Queue + BST)\n";
	cout << "7. Display Waiting Orders (Queue)\n";
	cout << "8. Show Next Waiting Order (Front / Peek)\n";
	cout << "9. Complete Next Order (Dequeue + Push)\n";
	cout << "10. Cancel Waiting Order (Queue + BST Delete)\n";
	cout << "11. Display Completed Orders (Stack)\n";
	cout << "12. Show Latest Completed Order (Peek)\n";
	cout << "13. Remove Latest Order from History (Pop)\n";
	cout << "14. Search Ticket by ID (BST)\n";
	cout << "15. Display Tickets Inorder (BST)\n";
	cout << "16. Display Tickets Preorder (BST)\n";
	cout << "17. Show Current Counts and Empty States\n";
	cout << "18. Exit\n";
	cout << "================================================\n";
}
void showLatestCompletedOrder() {
	cout << "\n--- Latest Completed Order ---\n";

	Ticket ticket;

	if (!peekCompletedOrders(ticket)) {
		cout << "There are no completed orders in the history.\n";
		return;
	}
	printTicket(ticket);
}
void removeLatestCompletedOrder() {


	Ticket ticket;

	if (!popCompletedOrders(ticket)) {
		cout << "The Stack is empty.\n";
		return;
	}
	cout << "Latest completed order removed from history.\n";
}
int main() {
	int choice;
	while (true) {
		displaymenu();

		choice = readInt("Enter your choice: ");

		if (inputclosed) {
			break;
		}
		switch (choice) {
		case 1:
			addMenuitem();
			break;

		case 2:
			displayMenuItems();
			break;

		case 3:
			searchItembyID();
			break;

		case 4:
			updateMenuItem();
			break;

		case 5:
			deleteMenuItem();
			break;

		case 6:
			placeNewOrder();
			break;

		case 7:
			displayWaitingTicket();
			break;

		case 8:
			shownextorder();
			break;

		case 9:
			completeNextOrder();
			break;

		case 10:
			cancleWaitingOrder();
			break;

		case 11:
			displayCompletedOrders();
			break;

		case 12:
			showLatestCompletedOrder();
			break;

		case 13:
			removeLatestCompletedOrder();
			break;

		case 14:
			searchTicketById();
			break;

		case 15:
			cout << "\n--- BST Inorder Traversal ---\n";
			inorderTicket(ticketRoot);
			break;

		case 16:
			cout << "\n--- BST Preorder Traversal ---\n";
			preorderTicket(ticketRoot);
			break;

		case 17:
			showCounts();
			break;

		case 18:
			cout << "Exiting Restaurant Kitchen Tracker.\n";
			return 0;

		default:
			cout << "Invalid choice. Please enter a number from 1 to 18.\n";

		}
	}
	return 0;
}