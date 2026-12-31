/*
----------------------------------------------------------------------------
                         STUDENT PROJECT SUBMISSION
----------------------------------------------------------------------------
Project Title : Student Gaming, Knowledge and Budget Management System
Acronym       : SGKBMS
Project Type  : Console-Based C++ Application
Language      : C++
Description   : An integrated student platform featuring:
                1. Tic-Tac-Toe (two-player and computer modes)
                2. Smart Quiz Challenge (C++ and General Knowledge)
                3. Student Budget Management
                4. Quiz Score History
Specific objectives:
               1,Entertainment: Provide students with an opportunity to enjoy Tic-Tac-Toe, either against a computer or another player.
               2,Knowledge improvement: Help students improve their programming and general knowledge through the Smart Quiz Challenge.
               3,Financial management: Enable students to set monthly spending limits, record expenses, monitor their remaining balance, and view financial reports.
               4,Performance tracking: Allow students to review their previous quiz scores through the quiz score history feature.
               5,User guidance: Provide clear instructions on how to play the games and use the system.
               6,Programming practice: Demonstrate the practical application of C++ programming concepts, including functions, arrays, structures, pointers, and file handling.
Prepared by   : Group 6 Member's
                       1,Yeabisira Getinet Arega...................BDU1803258
                       2,Yohannis Chekol Gebrai...................BDU1803382
                       3,Yididiya Mebratu Shumye.................BDU1802643
                       4,Fikir Hailu Dessalegn.........................BDU1801449
                       5,Esmetedin Muhamed Seyid................BDU1801307
                       6,Hana Ababu Taddese..........................BDU1801671
Department    : Software Engineering
University    : Bahir Dar University(BiT)
Course        : C++ programming
Instructor    : Tirudel A
Submission    : 22\04\2019 E.C
----------------------------------------------------------------------------
*/
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

const int MAX_TRANSACTIONS = 100;
const int MAX_QUESTIONS = 10;

struct Transaction {
    string type;
    double amount;
    string description;
    string date; // Date of the transaction
};

struct Question {
    string question;
    string options[4];
    int correctAnswer;
};

//      Global variable
Transaction transactions[MAX_TRANSACTIONS];
int transactionCount = 0;
bool transactionFileOverflow = false;

double monthlySpendingLimit = 0;
string savedBudgetMonth = "";

// ---------- INPUT FUNCTIONS ----------

/* Reads one line. Closes the program if input has ended,
so the input loops can never run forever.*/

string readLine(string message) {
    string line;
    cout << message;
    if (!getline(cin, line)) {
        cout << "\nInput closed. Exiting.\n";
        exit(0);
    }
    return line;
}

int readInt(string message, int min, int max) {
    int value;
    char extra;

    while (true) {
        stringstream ss(readLine(message));

        if (ss >> value && !(ss >> extra)
            && value >= min && value <= max) {
            return value;
        }
        cout << "Please enter a number from "
             << min << " to " << max << ".\n";
    }
}
double readAmount(string message) {
    double value;
    char extra;

    while (true) {
        stringstream ss(readLine(message));

        if (ss >> value && !(ss >> extra)
            && value >= 0.01 && value <= 1000000000) {
            return value;
        }
        cout << "Enter an amount from 0.01 to 1000000000.\n";
    }
}
string readText(string message) {
    while (true) {
        string value = readLine(message);

        // Reject empty text and text that is only spaces
        if (value.find_first_not_of(" \t") != string::npos) {
            // '|' separates fields in our files
            for (int i = 0; i < (int)value.length(); i++) {
                if (value[i] == '|')
                    value[i] = '/';
            }
            return value;
        }
         cout << "Input cannot be empty.\n";
    }
}
/*-------------------------------------
      MODULE 1: TIC-TAC-TOE
--------------------------------------*/
void displayBoard(char board[3][3]) {
    cout << "\n";

    for (int i = 0; i < 3; i++) {
        cout << " " << board[i][0] << " | " << board[i][1]
             << " | " << board[i][2] << "\n";

        if (i < 2)
            cout << "---+---+---\n";
    }
   cout << "\n";
}
char checkWinner(char board[3][3]) {

    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return board[i][0];

        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
            return board[0][i];
    }

    // Check diagonals
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return board[1][1];

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return board[1][1];

    return ' ';
}
bool isFree(char board[3][3], int position) {
    char cell = board[(position - 1) / 3][(position - 1) % 3];
    return cell != 'X' && cell != 'O';
}

// Returns a position where 'mark' would win, or 0 if none
int findWinningMove(char board[3][3], char mark) {
    for (int p = 1; p <= 9; p++) {
        if (!isFree(board, p))
            continue;

        int row = (p - 1) / 3;
        int col = (p - 1) % 3;
        char old = board[row][col];

        board[row][col] = mark;
        bool wins = (checkWinner(board) == mark);
        board[row][col] = old;

        if (wins)
            return p;
    }
    return 0;
}
// Easy: random move.
int easyComputerMove(char board[3][3]) {
    int move = 0;
    while (move == 0) {
        int p = rand() % 9 + 1;
        if (isFree(board, p)) move = p;
    }
    return move;
}
// Medium: win if possible, block the player, otherwise play randomly.
int mediumComputerMove(char board[3][3]) {
    int move = findWinningMove(board, 'O');
    if (move == 0) move = findWinningMove(board, 'X');
    if (move == 0) move = easyComputerMove(board);
    return move;
}
// Minimax evaluates possible outcomes
int minimax(char board[3][3], bool computerTurn) {
    char winner = checkWinner(board);
    if (winner == 'O') return 10;
    if (winner == 'X') return -10;

    bool hasMove = false;
    for (int p = 1; p <= 9; p++)
        if (isFree(board, p)) { hasMove = true; break; }
    if (!hasMove) return 0;

    int bestScore = computerTurn ? -1000 : 1000;
    for (int p = 1; p <= 9; p++) {
        if (!isFree(board, p)) continue;
        int r = (p - 1) / 3, c = (p - 1) % 3;
        char mark = computerTurn ? 'O' : 'X';
        char old = board[r][c];
        board[r][c] = mark;
        int score = minimax(board, !computerTurn);
        board[r][c] = old;
        if (computerTurn && score > bestScore) bestScore = score;
        if (!computerTurn && score < bestScore) bestScore = score;
    }
    return bestScore;
}
int hardComputerMove(char board[3][3]) {
    //Take an immediate win before searching further.
    int win = findWinningMove(board, 'O');
    if (win != 0) return win;

    int bestMove = 0, bestScore = -1000;
    for (int p = 1; p <= 9; p++) {
        if (!isFree(board, p)) continue;
        int r = (p - 1) / 3, c = (p - 1) % 3;
        char old = board[r][c];
        board[r][c] = 'O';
        int score = minimax(board, false);
        board[r][c] = old;
        if (score > bestScore) { bestScore = score; bestMove = p; }
    }
    return bestMove;
}
int computerMove(char board[3][3], int difficulty) {
    if (difficulty == 1) return easyComputerMove(board);
    if (difficulty == 2) return mediumComputerMove(board);
    return hardComputerMove(board);
}
void playTicTacToe() {

    char board[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}
    };
    char currentPlayer = 'X';
    char winner = ' ';
    int moves = 0;
    cout << "\n --+--+--+--+--+TIC-TAC-TOE --+--+--+--+--+\n";
    cout << "1. Two players\n";
    cout << "2. Play against the computer\n";

    bool vsComputer = (readInt("Choose a mode: ", 1, 2) == 2);
    int difficulty = 2;
    if (vsComputer) {
        cout << "Computer difficulty:\n";
        cout << "1. Easy (random moves)\n";
        cout << "2. Medium (win and block)\n";
        cout << "3. Hard (strategic play)\n";
        difficulty = readInt("Choose difficulty: ", 1, 3);
    }
    while (moves < 9 && winner == ' ') {

        displayBoard(board);

        int position;

        if (vsComputer && currentPlayer == 'O') {
            position = computerMove(board, difficulty);
            cout << "Computer chooses " << position << ".\n";
        }
        else {
            cout << "Player " << currentPlayer << "'s turn.\n";
            position = readInt("Choose a position (1-9): ", 1, 9);

            if (!isFree(board, position)) {
                cout << "That position is already occupied!\n";
                continue;
            }
        }
        
        board[(position - 1) / 3][(position - 1) % 3] = currentPlayer;
        moves++;
        winner = checkWinner(board);
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    displayBoard(board);

    if (winner == ' ')
        cout << "The game is a draw!\n";
    else if (vsComputer && winner == 'O')
        cout << "The computer wins!\n";
    else
        cout << "Congratulations! Player " << winner << " wins!\n";
}
void displayTicTacToeInstructions() {

    cout << "\n--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+*\n";
    cout << "       HOW TO PLAY TIC-TAC-TOE\n";
    cout << "--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+*\n";

    cout << "\n1. The game is played on a 3x3 board.\n";

    cout << "2. Two players take turns placing their marks.\n";

    cout << "3. Player 1 uses X and Player 2 uses O.\n";

    cout << "4. When playing against the computer:\n";
    cout << "   You use X and the computer uses O.\n";

    cout << "5. Choose a position from 1 to 9.\n";

    cout << "6. You cannot choose an occupied position.\n";

    cout << "7. The first player to get three marks in a\n";
    cout << "   row, column, or diagonal wins.\n";

    cout << "8. If all nine positions are filled without\n";
    cout << "   a winner, the game ends in a draw.\n";

    cout << "\n--+--+--+--+--+BOARD POSITIONS --+--+--+--+--+\n";

    cout << " 1 | 2 | 3\n";
    cout << "---+---+---\n";
    cout << " 4 | 5 | 6\n";
    cout << "---+---+---\n";
    cout << " 7 | 8 | 9\n";

    cout << "\n--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+*\n";
}
void ticTacToeMenu() {

    int choice;

    do {
        cout << "\n--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+\n";
        cout << "          TIC-TAC-TOE GAME\n";
        cout << "--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+\n";

        cout << "1. Start Game\n";
        cout << "2. How to Play the Game\n";
        cout << "3. Return to Main Menu\n";

        cout << "--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+\n";

        choice = readInt("Choose an option: ", 1, 3);

        switch (choice) {

            case 1:
                do {
                    playTicTacToe();

                } while (
                    readInt("Play again? (1 = Yes, 2 = No): ", 1, 2) == 1
                );
                break;

            case 2:
                displayTicTacToeInstructions();
                break;

            case 3:
                cout << "\nReturning to SGKBMS Main Menu...\n";
                break;
        }

    } while (choice != 3);
}
/*-------------------------------------------------------
             MODULE 2: SMART QUIZ CHALLENGE
--------------------------------------------------------*/
void saveQuizScore(string name, int score, string category) {

    ofstream file("quiz_scores.txt", ios::app);

    if (file << name << "|" << score << "|" << MAX_QUESTIONS
             << "|" << category << "\n")
        cout << "Quiz result saved successfully.\n";
    else
        cout << "Unable to save quiz result.\n";
}
void displayQuizHistory() {

    ifstream file("quiz_scores.txt");
    string line, name, score, total, category, bestName;
    int bestScore = -1;
    double bestPercent = -1;

    cout << "\n--+--+--+--+--+QUIZ SCORE HISTORY--+--+--+--+--+\n";

    while (getline(file, line)) {

        stringstream ss(line);
        getline(ss, name, '|');
        getline(ss, score, '|');

        if (!getline(ss, total, '|'))
            continue;
      
        category.clear();
        getline(ss, category);

        int points, outOf;
        char extra;
        stringstream scoreStream(score);
        stringstream totalStream(total);

 // Reject malformed numeric fields instead of displaying misleading history.
        if (!(scoreStream >> points) || (scoreStream >> extra) ||
            !(totalStream >> outOf) || (totalStream >> extra) ||
            points < 0 || outOf <= 0 || points > outOf)
            continue;

        cout << "Student: " << name
             << " | Score: " << points << "/" << total;
        if (category != "") cout << " | Category: " << category;
        cout << "\n";

 // Compare percentages, since quizzes may differ in length
        if (points * 100.0 / outOf > bestPercent) {
            bestPercent = points * 100.0 / outOf;
            bestScore = points;
            bestName = name;
        }
    }
    if (bestScore < 0)
        cout << "No quiz results available yet.\n";
    else
        cout << "\nTop score: " << bestName
             << " (" << fixed << setprecision(1)
             << bestPercent << "%)\n";
}
void startQuiz() {

    Question cppQuestions[MAX_QUESTIONS] = {
        {"Which language is used to develop this project?", {"Python", "C++", "Java", "HTML"}, 2},
        {"Which symbol ends a C++ statement?", {".", ":", ";", ","}, 3},
        {"Which data type stores whole numbers?", {"int", "float", "double", "string"}, 1},
        {"Which return type means a function returns nothing?", {"int", "null", "void", "return"}, 3},
        {"Which structure stores multiple values of the same type?", {"Array", "Function", "Loop", "Variable"}, 1},
        {"Which object is used to display output in C++?", {"cin", "cout", "getline", "return"}, 2},
        {"Which loop always runs at least once?", {"for", "while", "do-while", "if"}, 3},
        {"What is the index of the first element of an array?", {"0", "1", "-1", "10"}, 1},
        {"Which keyword groups different data types together?", {"switch", "struct", "break", "const"}, 2},
        {"Which keyword makes a value unchangeable?", {"static", "void", "new", "const"}, 4}
    };

    Question generalQuestions[MAX_QUESTIONS] = {
        {"What is the largest ocean on Earth?", {"Atlantic", "Indian", "Arctic", "Pacific"}, 4},
        {"Which planet is known as the Red Planet?", {"Venus", "Mars", "Jupiter", "Mercury"}, 2},
        {"What is the capital city of Japan?", {"Seoul", "Beijing", "Tokyo", "Bangkok"}, 3},
        {"How many continents are commonly recognized?", {"5", "6", "7", "8"}, 3},
        {"Which gas do plants absorb from the atmosphere?", {"Oxygen", "Carbon dioxide", "Nitrogen", "Hydrogen"}, 2},
        {"What is the chemical formula for water?", {"CO2", "O2", "H2O", "NaCl"}, 3},
        {"Which is the largest mammal?", {"African elephant", "Blue whale", "Giraffe", "Hippopotamus"}, 2},
        {"How many sides does a hexagon have?", {"5", "6", "7", "8"}, 2},
        {"Which instrument is used to measure temperature?", {"Barometer", "Thermometer", "Compass", "Ruler"}, 2},
        {"Which country is famous for the ancient pyramids of Giza?", {"Greece", "Egypt", "India", "Mexico"}, 2}
    };

    cout <<"\n--+--+--+--+--+SMART QUIZ CHALLENGE --+--+--+--+--+\n";
    cout << "1. C++ Programming\n";
    cout << "2. General Knowledge\n";
    int categoryChoice = readInt("Choose a category: ", 1, 2);

    string category;
    Question *questions;
    if (categoryChoice == 1) {
        category = "C++ Programming";
        questions = cppQuestions;
    } else {
        category = "General Knowledge";
        questions = generalQuestions;
    }

    string name = readText("Enter your name: ");
    cout << "\nCategory: " << category << "\n";
    cout << MAX_QUESTIONS << " questions, 1 point each. Answer with 1 to 4.\n";
// Shuffle the question order.
    for (int i = MAX_QUESTIONS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Question temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }
    int score = 0;
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        cout << "\nQuestion " << i + 1 << ": " << questions[i].question << "\n";
        for (int j = 0; j < 4; j++)
            cout << j + 1 << ". " << questions[i].options[j] << "\n";

        int answer = readInt("Your answer (1-4): ", 1, 4);
        if (answer == questions[i].correctAnswer) {
            cout << "Correct answer!\n";
            score++;
        } else {
            cout << "Incorrect! Correct answer: "
                 << questions[i].options[questions[i].correctAnswer - 1] << "\n";
        }
    }
    double percentage = (score * 100.0) / MAX_QUESTIONS;
    cout << "\n========== QUIZ RESULTS ==========\n";
    cout << "Student: " << name << "\n";
    cout << "Category: " << category << "\n";
    cout << "Your score: " << score << "/" << MAX_QUESTIONS << "\n";
    cout << fixed << setprecision(1) << "Percentage: " << percentage << "%\n";

    if (percentage >= 80) cout << "Excellent performance!\n";
    else if (percentage >= 50) cout << "Good effort! Keep practicing.\n";
    else cout << "Keep studying. You can improve!\n";

    saveQuizScore(name, score, category);
}
// Returns today's date as YYYY-MM-DD.
string getCurrentDate() {
    time_t now = time(0);
    tm *local = localtime(&now);

    stringstream date;
    date << (local->tm_year + 1900) << "-"
         << setfill('0') << setw(2) << (local->tm_mon + 1) << "-"
         << setfill('0') << setw(2) << local->tm_mday;

    return date.str();
}
// Returns the current month as YYYY-MM.
string getCurrentMonth() {
    return getCurrentDate().substr(0, 7);
}	
/* ==========================================
          MODULE 3: STUDENT BUDGET MANAGEMENT
============================================*/
bool isValidTransactionDate(string date) { // checks a complete calender  (YYYY-MM-DD) format
    if (date.length() != 10 || date[4] != '-' || date[7] != '-')
        return false;

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit(static_cast<unsigned char>(date[i])))
            return false;
    }
     int year = 0, month = 0, day = 0;
    stringstream(date.substr(0, 4)) >> year;
    stringstream(date.substr(5, 2)) >> month;
    stringstream(date.substr(8, 2)) >> day;

    if (year < 1900 || month < 1 || month > 12 || day < 1)
        return false;
   int daysInMonth[] = {31, 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31};
    bool leapYear = (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);
    if (leapYear) daysInMonth[1] = 29;

    return day <= daysInMonth[month - 1];
}
void loadTransactions() {

    ifstream file("budget.txt");
    string line;
    while (getline(file, line)) {
 // Do not silently discard records beyond the fixed array capacity.
 // The overflow flag prevents later saves from overwriting unseen records.
        if (transactionCount >= MAX_TRANSACTIONS) {
            transactionFileOverflow = true;
            cout << "Warning: budget.txt contains more than "
                 << MAX_TRANSACTIONS
                 << " records. Only the first records can be displayed; "
                 << "saving is disabled to protect the remaining data.\n";
            break;
        }

        stringstream ss(line);
        string type, amountText, description;

        getline(ss, type, '|');
        getline(ss, amountText, '|');
        getline(ss, description, '|');

        // New records contain a fourth field (date).
        // Older records are still accepted; their date remains empty.
        string date;
        getline(ss, date, '|');

        stringstream amountStream(amountText);
        double amount;
        char extra;

        if ((type != "Income" && type != "Expense") ||
            !(amountStream >> amount) || (amountStream >> extra) || amount <= 0 ||
            (!date.empty() && !isValidTransactionDate(date)))
            continue;

        transactions[transactionCount].type = type;
        transactions[transactionCount].amount = amount;
        transactions[transactionCount].description = description;
        transactions[transactionCount].date = date;
        transactionCount++;
    }
}
bool saveTransactions() {

    if (transactionFileOverflow) {
        cout << "Cannot save changes: budget.txt contains more records than "
             << MAX_TRANSACTIONS << ". This protects records that were not loaded.\n";
        return false;
    }
    ofstream file("budget.txt");
    if (!file) {
        cout << "Error opening budget.txt for writing.\n";
        return false;
    }
 // Without this, large amounts are saved rounded (1.23457e+06)
    file << fixed << setprecision(2);

    for (int i = 0; i < transactionCount; i++) {
        file << transactions[i].type << "|"
             << transactions[i].amount << "|"
             << transactions[i].description << "|"
             << transactions[i].date << "\n";
    }

    file.close();

    if (file.fail()) {
        cout << "Error saving budget records.\n";
        return false;
    }
    return true;
}
double calculateTotal(string type) {

    double total = 0;

    for (int i = 0; i < transactionCount; i++) {
        if (transactions[i].type == type)
            total += transactions[i].amount;
    }
    return total;
}
void addTransaction(string type) {

    if (transactionFileOverflow) {
        cout << "Cannot add records safely because budget.txt exceeds the "
             << MAX_TRANSACTIONS << "-record capacity.\n";
        return;
    }

    if (transactionCount >= MAX_TRANSACTIONS) {
        cout << "Transaction storage is full!\n";
        return;
    }
    cout << "\n--+--+--+--+--+ADD " << type << "--+--+--+--+--+\n";

    transactions[transactionCount].type = type;
    transactions[transactionCount].amount =
        readAmount("Enter amount (ETB): ");
    transactions[transactionCount].description =
        readText("Enter description: ");
    transactions[transactionCount].date = getCurrentDate();
    transactionCount++;

    if (saveTransactions())
        cout << type << " recorded successfully!\n";
}
// Load the spending limit saved for the current month.
void loadMonthlyBudget() {
    ifstream file("monthly_budget.txt");
    string month;
    double limit;

    if (file >> month >> limit) {
        if (month == getCurrentMonth() && limit > 0) {
            savedBudgetMonth = month;
            monthlySpendingLimit = limit;
        }
    }
}
// Save this month's spending limit so it remains available next time.
bool saveMonthlyBudget() {
    ofstream file("monthly_budget.txt");

    if (!file) {
        cout << "Error saving the monthly spending limit.\n";
        return false;
    }
    file << savedBudgetMonth << " "
         << fixed << setprecision(2)
         << monthlySpendingLimit << "\n";
    file.close();

    if (file.fail()) {
        cout << "Error saving the monthly spending limit.\n";
        return false;
    }
    return true;
}
// Add only expenses recorded during the current calendar month.
double calculateCurrentMonthExpenses() {
    double total = 0;
    string currentMonth = getCurrentMonth();

    for (int i = 0; i < transactionCount; i++) {
        if (transactions[i].type == "Expense" &&
            transactions[i].date.length() >= 7 &&
            transactions[i].date.substr(0, 7) == currentMonth) {
            total += transactions[i].amount;
        }
    }
    return total;
}
void setMonthlySpendingLimit() {
    cout << "\n--+--+--+--+--+SET MONTHLY SPENDING LIMIT--+--+--+--+--+\n";
    cout << "Current month: " << getCurrentMonth() << "\n";

    double newLimit = readAmount("Enter your monthly spending limit (ETB): ");

    monthlySpendingLimit = newLimit;
    savedBudgetMonth = getCurrentMonth();

    if (saveMonthlyBudget()) {
        cout << "Monthly spending limit saved successfully!\n";

        double spent = calculateCurrentMonthExpenses();
        if (spent > monthlySpendingLimit) {
            cout << "Warning: Your expenses this month already exceed the new limit.\n";
        }
    }
}
void displayMonthlyBudget() {
    double spent = calculateCurrentMonthExpenses();

    cout << "\n--+--+--+--+--+ MONTHLY BUDGET --+--+--+--+--+\n";
    cout << "Month: " << getCurrentMonth() << "\n";
    cout << fixed << setprecision(2);

    if (monthlySpendingLimit <= 0 ||
        savedBudgetMonth != getCurrentMonth()) {
        cout << "Monthly spending limit: Not set\n";
        cout << "Expenses this month: " << spent << " ETB\n";
        cout << "Set a monthly spending limit to track how much remains.\n";
        return;
    }
    double remaining = monthlySpendingLimit - spent;
    double percentage = (spent / monthlySpendingLimit) * 100.0;

    cout << "Monthly spending limit: " << monthlySpendingLimit << " ETB\n";
    cout << "Spent this month:       " << spent << " ETB\n";

    if (remaining > -0.005)
        cout << "Remaining budget:       " << (remaining > 0 ? remaining : 0) << " ETB\n";
    else
        cout << "Over budget by:         " << -remaining << " ETB\n";

    cout << "Budget used:             " << percentage << "%\n";

    if (remaining < -0.005)
        cout << "Status: You have exceeded your monthly spending limit!\n";
    else if (remaining < 0.005)
        cout << "Status: You have used your entire monthly budget.\n";
    else if (percentage >= 80)
        cout << "Status: Warning! You have used at least 80% of your budget.\n";
    else
        cout << "Status: You are within your monthly budget.\n";
}
void displayBudgetSummary() {

    double income = calculateTotal("Income");
    double expenses = calculateTotal("Expense");
    double balance = income - expenses;

    cout << "\n--+--+--+--+--+ BUDGET SUMMARY --+--+--+--+--+\n";
    cout << fixed << setprecision(2);
    cout << "Total Income:    " << income << " ETB\n";
    cout << "Total Expenses:  " << expenses << " ETB\n";
    cout << "Current Balance: " << balance << " ETB\n";

    // Small margin because decimals are not stored exactly
    if (balance > 0.005)
        cout << "Status: You have money remaining.\n";
    else if (balance < -0.005)
        cout << "Status: Your expenses exceed your income!\n";
    else
        cout << "Status: Your income and expenses are equal.\n";
}
void displayTransactions() {

    cout << "\n--+--+--+--+--+ TRANSACTION HISTORY --+--+--+--+--+\n";

    if (transactionCount == 0) {
        cout << "No transactions recorded yet.\n";
        return;
    }
    cout << fixed << setprecision(2);

    for (int i = 0; i < transactionCount; i++) {
        cout << i + 1 << ". " << transactions[i].type << " | "
             << transactions[i].amount << " ETB | "
             << transactions[i].description;
        if (transactions[i].date != "")
            cout << " | " << transactions[i].date;
        cout << "\n";
    }
}
void deleteTransaction() {

    if (transactionFileOverflow) {
        cout << "Cannot delete records safely while budget.txt exceeds the "
             << MAX_TRANSACTIONS << "-record capacity.\n";
        return;
    }
    displayTransactions();

    if (transactionCount == 0)
        return;

    int number = readInt("Number to delete (0 to cancel): ",
                         0, transactionCount);
    if (number == 0 ||
        readInt("Are you sure? (1 = Yes, 2 = No): ", 1, 2) == 2)
        return;
    // Shift later records one place back
    for (int i = number - 1; i < transactionCount - 1; i++)
        transactions[i] = transactions[i + 1];

    transactionCount--;

    if (saveTransactions())
        cout << "Transaction deleted.\n";
}
// Checks that a month is entered in the correct YYYY-MM format.
bool isValidReportMonth(string month) {
    if (month.length() != 7 || month[4] != '-')
        return false;

    for (int i = 0; i < 7; i++) {
        if (i == 4)
            continue;
        if (!isdigit(static_cast<unsigned char>(month[i])))
            return false;
    }
    int year = 0;
    int monthNumber = 0;

    stringstream yearStream(month.substr(0, 4));
    stringstream monthStream(month.substr(5, 2));

    yearStream >> year;
    monthStream >> monthNumber;

    return year >= 1900 && year <= 9999 &&
           monthNumber >= 1 && monthNumber <= 12;
}
// Shows the records and totals of any chosen month.
void displayMonthlyReport() {
    string month;

    do {
        month = readText("Enter month (YYYY-MM, e.g. 2026-12): ");

        if (!isValidReportMonth(month))
            cout << "Invalid month. Enter a valid year and month, such as 2026-12.\n";

    } while (!isValidReportMonth(month));

    double income = 0, expenses = 0;
    int found = 0;

    cout << "\n--+--+--+--+--+ REPORT FOR " << month << "--+--+--+--+--+\n";
    cout << fixed << setprecision(2);

    for (int i = 0; i < transactionCount; i++) {
        if (transactions[i].date.length() != 10 ||
            transactions[i].date.substr(0, 7) != month)
            continue;

        cout << transactions[i].date << " | " << transactions[i].type
             << " | " << transactions[i].amount << " ETB | "
             << transactions[i].description << "\n";

        if (transactions[i].type == "Income")
            income += transactions[i].amount;
        else
            expenses += transactions[i].amount;
        found++;
    }
    if (found == 0) {
        cout << "No records found for that month.\n";
        return;
    }
    cout << "Income: " << income << " ETB\n";
    cout << "Expenses: " << expenses << " ETB\n";
    cout << "Balance: " << income - expenses << " ETB\n";
}
void budgetMenu() {
    int choice;
    do {
        cout << "\n--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+\n";
        cout << "      STUDENT BUDGET MANAGEMENT\n";
        cout << "--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+\n";
        cout << "1. Add Income\n";
        cout << "2. Add Expense\n";
        cout << "3. View Budget Summary\n";
        cout << "4. View Transactions\n";
        cout << "5. Delete a Transaction\n";
        cout << "6. Set Monthly Spending Limit\n";
        cout << "7. View Monthly Budget\n";
        cout << "8. View Monthly Report\n";
        cout << "9. Return to Main Menu\n";

        choice = readInt("Choose an option: ", 1, 9);

        switch (choice) {
            case 1: addTransaction("Income"); break;
            case 2: addTransaction("Expense"); break;
            case 3: displayBudgetSummary(); break;
            case 4: displayTransactions(); break;
            case 5: deleteTransaction(); break;
            case 6: setMonthlySpendingLimit(); break;
            case 7: displayMonthlyBudget(); break;
            case 8: displayMonthlyReport(); break;
        }
    } while (choice != 9);
}
/* ------------------------------------------------------
                            MAIN MENU
 ---------------------------------------------------------*/
void displayMainMenu() {
    cout << "\n--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+\n";
    cout << "             SGKBMS\n";
    cout << "       Student Games, Quiz and Budget\n";
    cout << "           Management System\n";
    cout << "--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+\n";
    cout << "1. Tic-Tac-Toe Game\n";
    cout << "2. Smart Quiz Challenge\n";
    cout << "3. Student Budget Management\n";
    cout << "4. View Quiz Score History\n";
    cout << "5. Exit System\n";
    cout << "--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+\n";
}
int main() {
    srand(time(0));      // different random numbers each run
    loadTransactions();  // restore saved budget records
    loadMonthlyBudget(); // restore this month's spending limit

    cout << "\nWelcome to SGKBMS!\n";
    cout << "Your integrated student platform.\n";

    int choice;
    do {
        displayMainMenu();
        choice = readInt("Enter your choice: ", 1, 5);
        switch (choice) {
            case 1:ticTacToeMenu();
                break;
            case 2: startQuiz(); break;
            case 3: budgetMenu(); break;
            case 4: displayQuizHistory(); break;
            case 5:
                cout << "\nThank you for using SGKBMS!\nGoodbye!\n";
                break;
        }
    } while (choice != 5);
    return 0;
}