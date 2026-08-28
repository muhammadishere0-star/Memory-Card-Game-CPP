#include<iostream>
#include<cstdlib> // to use rand() and srand() - for random numbers
#include<ctime> // to use time() function so that rand() always generate a new number with the help of time from 1970
using namespace std;

const int rows = 4;
const int cols = 4;
// 4 x 4 = 16 , which make 8 pairs of card.

char grid[rows][cols]; // to convert 1D array to 2D array
bool revealed[rows][cols]; // this will hide the cards.

//--Function 1
void setupGrid() {
    char values[rows * cols]; // 16
    int totalPairs = (rows * cols) / 2; // 8

    // Making 8 pairs by storing A,A , B,B , C,C ... H,H in an array.
    int index=0;
    for (int i=0; i<totalPairs; i++) {
        char chrctr = 'A' + i;
        values[index++] = chrctr; // first store then increment 0 -> 1
        values[index++] = chrctr; // first store then increment 1 -> 2
    }

    // Shuffle every card so everytime we play. We don't get bored.
    for (int i = (rows * cols) - 1; i > 0; i--) {
        int j = rand() % (i+1); // rand() function will generate the random number everytime.
        // Example : 5420 % 16 = 12 (Answer can never be >= 16)
        int temp = values[i]; // value[15] - H
        values[i] = values[j]; // value[12] - G
        values[j] = temp;  // swapped H with G
    }

    // Shifting 1D array to 2D array
    index = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            grid[i][j] = values[index++]; // first store then increment
            revealed[i][j] = false; // everything hidden at start
        }
    }
}

//--Function 2
void displayGrid() {
    cout << "\n   ";
    for (int j = 0; j < cols; j++) {
        cout << j << "   ";
    }
    cout << endl;

    for (int i = 0; i < rows; i++) {
        cout << i << "  ";
        for (int j = 0; j < cols; j++) {
            if (revealed[i][j]) {
                cout << grid[i][j] << "   "; // if matched then show
            }
            else
                cout << "*" << "   "; // otherwise hide
        }
        cout << endl;
    }
}
//--Function 3
bool isGameComplete() {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (!revealed[i][j])
                return false; // if one card is hidden then it will return false. And will display the game again.
        }
    }
    return true;
}
//--Function 4
void getInput(int &row, int &col) {
    while (true) {
        cout << "Enter Row (0-3): " << endl;
        cin >> row;
        cout << "Enter Col (0-3): " << endl;
        cin >> col;
        if (row < 0 || row >= rows || col < 0 || col >= cols) {
            cout << "The entered input is not valid" << endl;
        }else if (revealed[row][col]) {
            cout << "Already revealed" << endl;
        }else {
            break;
        }
    }
}
//--Actual Main Code--//
int main() {
    srand(time(NULL)); // with this function a new random shuffle will formed.
    setupGrid();

    int attempts = 0;
    int matchFound = 0;
    int totalPairs = (rows * cols) / 2;

    cout << "-------K--------Memory Card Game-------O-------" << endl;
    while (!isGameComplete()) {
        displayGrid();

        int r1,c1,r2,c2;
        // first card
        cout << ">><<First Card>><<  " << endl;
        getInput(r1,c1);

        //second card
        cout << ">><<Second Card>><<  " << endl;
        do {
            getInput(r2,c2);
            if (r1 == r2 && c1 == c2)
                cout << " Already Selected";
        }while (r1 == r2 && c1 == c2);
        attempts++;
        cout << "You selected: " << grid[r1][c1] << " and " << grid[r2][c2] << endl;

        if (grid[r1][c1] == grid[r2][c2]) {
            cout << " --<<>> MATCHED <<>>-- " << endl;
            revealed[r1][c1] = true;
            revealed[r2][c2] = true;
            matchFound++;
        } else {
            cout << " --<<>> NOT MATCHED | Try again. <<>>-- " << endl;
        }
    }
    displayGrid();
    cout << " -<-->- GAME COMPLETE! -<-->- " << endl;
    cout << " ---------Your Score---------" << endl;
    cout << "Total Pairs Matched: " << matchFound << "/" << totalPairs << endl;
    cout << "Total Attempts: " << attempts << endl;

    if (attempts < 25) {
        cout << "PASSED" << endl;
    }else
        cout << "FAILED" << endl;

    return 0;
}