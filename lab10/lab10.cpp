/* Zad 1. Zmodyfikuj kod 10_01, a precyzyjniej funkcjê insertNode(...). Teraz dzia³a ona tak (linie 21-
24) ¿e je¿eli lista ju¿ istnieje (bo wtedy head! = nullptr i nie wejdziemy do linii 19), to linie 22-24 iteruj¹
od pierwszego do ostatniego elementu listy. Jak lista bêdzie mieæ milion elementów (nawet mniej) to bêdzie
widaæ, jak nieefektywny jest to kod. Tak wiêc: niech program wprowadzi nowy globalny wskaŸnik na Node o
nazwie lastAdded, który bêdzie zawiera adres ostatnio stworzone elementu. I wtedy proszê pozbyæ siê kodu z
linii 21-24, i zmodyfikowaæ aktualn¹ 25 liniê, aby dodawa³ nowy element do lastAdded. Oczywiœcie trzeba go
wtedy przestawiæ na nowo dodany element, i przy okazji wprowadziæ modyfikacjê kodu z 18-20. Mówi¹c krótko:
program ma dzia³aæ tak samo, ale ¿eby dodaæ coœ na koniec listy, ma nie próbowaæ przechodziæ od pierwszego
do ostatniego jak to siê dzieje w liniach 21-24, tylko pamiêtaæ osobnym wskaŸnikiem który obiekt Node jest
tym ostatnio stworzonym, do którego dodajemy kolejny, tworzony kodem z linii 13-16. Czyli tak jak opisywa³
przyk³ad w tym pdfie wczeœniej, na stronie trzeciej.


#include <iostream>
#include <stdio.h>
using namespace std;

void insertNode(int key, string data);
void displayList();

struct Node { //kod 10_01
    int key = -1;
    string data = "";
    Node* next = nullptr;
};

Node* head = nullptr; //globalny wskaznik zawsze pokazujacy pierszy wezel
Node* lastAdded = nullptr; // wskaznik na ostatnio dodany element

void insertNode(int key, string data) {
    Node* newNode = new Node();
    newNode->key = key;
    newNode->data = data;
    newNode->next = nullptr;

    if (head == nullptr) { //jeœli nie ma 1. elementu
        head = newNode; //nowy element jest 1.
        lastAdded = newNode; // 1. jest tez ostatnim dodanym
    } else {
        lastAdded->next = newNode;
        lastAdded = newNode;
    }
}

void displayList() {
    Node* temp = head;
    while (temp != nullptr) {
        cout << "Key: " << temp->key << ", Data: " << temp->data << endl;
        temp = temp->next;
    }
}

int main() {
    int n, key;
    string data;
    cout << "Enter the number of nodes: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter key and data for node " << i + 1 << ": " << endl;
        cout << "Please write integer number: ";
        cin >> key;
        cout << "Please write any string: ";
        cin >> data;
        insertNode(key, data);
    }
     
    cout << "The entire list:" << endl;
    displayList();
}
*/

/* zad 2 */
#include <iostream>
#include <stdio.h>
using namespace std;

void insertNode(int key, string data);
void displayList();
void displayMenu();
void waitForEnter();
int convertToInteger(const char vector[], int size);

bool conversionFailed = false;

struct Node { //kod 10_01
    int key = -1;
    string data = "";
    Node* next = nullptr;
};

Node* head = nullptr; //globalny wskaznik zawsze pokazujacy pierszy wezel
Node* lastAdded = nullptr; // wskaznik na ostatnio dodany element

void insertNode(int key, string data) {
    Node* newNode = new Node();
    newNode->key = key;
    newNode->data = data;
    newNode->next = nullptr;

    if (head == nullptr) { //jeœli nie ma 1. elementu
        head = newNode; //nowy element jest 1.
        lastAdded = newNode; // 1. jest tez ostatnim dodanym
    }
    else {
        lastAdded->next = newNode;
        lastAdded = newNode;
    }
}

void displayList() {
    Node* temp = head;
    while (temp != nullptr) {
        cout << "Key: " << temp->key << ", Data: " << temp->data << endl;
        temp = temp->next;
    }
}

int main() {
    int n, key;
    string data;
    cout << "Enter the number of nodes to start with: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Enter key and data for node " << i + 1 << ": " << endl;
        cout << "Please write integer number: ";
        cin >> key;
        cout << "Please write any string: ";
        cin >> data;
        insertNode(key, data);
    }

    displayMenu();
    char choiceBuf[100];
    cin.getline(choiceBuf, 100);
    int choice = convertToInteger(choiceBuf, sizeof(choiceBuf));
    

    if (conversionFailed) { //conversionFailed=wpisano nie-liczb

        cout << "Invalid input." << endl;
        waitForEnter();

    }

    else {
        switch (choice)
        {
        case 1:
            for (int i = 0; i < n; i++) {
                cout << "Enter key and data for node " << i + 1 << ": " << endl;
                cout << "Please write integer number: ";
                cin >> key;
                cout << "Please write any string: ";
                cin >> data;
                insertNode(key, data);
            }
            break;

        case 2:

            break;
        case 3: /// co tu siê dzieje??
            cout << "The list:" << endl;
            displayList();
            break;
            
        default:
            break;

        }


    }
}

void displayMenu() {
    cout << "Choose action: " << endl
        << "1 - add an element to the list" << endl
        << "2 - remove an element" << endl
        << "3 - show list" << endl
        << "9 - exit program" << endl;
}

int convertToInteger(const char vector[], int size) {
    int result = 0;
    bool isNegative = false;

    for (int i = 0; i < size; ++i) {
        if (vector[i] == '\0')
            break; // Stop processing at the null-terminator

        if (isdigit(vector[i])) { // sprawdz czy znak to cyfra
            result = result * 10 + (vector[i] - '0'); //dla cyfr, konwertuj
        }
        else if (vector[i] == '-' && i == 0) {
            isNegative = true; // sprawdz czy liczba zaczyna sie od minusa
        }
        else if (vector[i] == '+' && i == 0) {
            continue; //a jak od plusa to ignoruj
        }
        else {
            if (conversionFailed == false) {
                cout << "Error. Incorrect input for integer type" << endl;
                conversionFailed = true;
            }
        }
    }
    return (isNegative ? -result : result);
}

void waitForEnter() {
    cout << endl << "Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
