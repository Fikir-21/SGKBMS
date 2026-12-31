#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <vector>
#include <cctype>

using namespace std;

// ============================================================
// SGKBMS GUI - Student Gaming, Knowledge and Budget Management
// SDL2 + SDL2_ttf | Android Cxxdroid compatible
// ============================================================

struct Color { Uint8 r, g, b, a; };
const Color BURGUNDY = {91, 25, 49, 255};
const Color ROSE = {190, 125, 139, 255};
const Color IVORY = {250, 244, 232, 255};
const Color DARK_ROSE = {120, 55, 72, 255};
const Color PALE_ROSE = {226, 190, 197, 255};
const Color WHITE = {255, 255, 255, 255};
const Color GREEN = {80, 170, 110, 255};
const Color RED = {205, 75, 75, 255};

enum Screen {
    DASHBOARD, TTT_MENU, MODE_SCREEN, DIFFICULTY_SCREEN, TTT_GAME,
    HOW_TO_PLAY, QUIZ_CATEGORY, QUIZ_NAME, QUIZ_QUESTION, QUIZ_RESULT,
    QUIZ_HISTORY, BUDGET_MENU, BUDGET_FORM, BUDGET_SUMMARY,
    BUDGET_TRANSACTIONS, MONTHLY_BUDGET, MONTHLY_REPORT
};

SDL_Renderer* gRenderer = nullptr;
TTF_Font* gFont = nullptr;
TTF_Font* gTitleFont = nullptr;

void drawText(const string& s, int x, int y, Color c = IVORY, bool center = true, TTF_Font* f = nullptr) {
    if (!f) f = gFont;
    if (!f || s.empty()) return;
    SDL_Color sc = {c.r, c.g, c.b, c.a};
    SDL_Surface* surf = TTF_RenderUTF8_Blended(f, s.c_str(), sc);
    if (!surf) return;
    SDL_Texture* tex = SDL_CreateTextureFromSurface(gRenderer, surf);
    if (!tex) { SDL_FreeSurface(surf); return; }
    SDL_Rect dst = {x, y, surf->w, surf->h};
    if (center) { dst.x -= dst.w / 2; dst.y -= dst.h / 2; }
    SDL_RenderCopy(gRenderer, tex, nullptr, &dst);
    SDL_DestroyTexture(tex);
    SDL_FreeSurface(surf);
}

void fillRect(SDL_Rect r, Color c) {
    SDL_SetRenderDrawColor(gRenderer, c.r, c.g, c.b, c.a);
    SDL_RenderFillRect(gRenderer, &r);
}
void outlineRect(SDL_Rect r, Color c) {
    SDL_SetRenderDrawColor(gRenderer, c.r, c.g, c.b, c.a);
    SDL_RenderDrawRect(gRenderer, &r);
}
bool inside(SDL_Rect r, int x, int y) {
    return x >= r.x && x <= r.x + r.w && y >= r.y && y <= r.y + r.h;
}
void button(SDL_Rect r, const string& label, int mx, int my, Color bg = ROSE, int fontSize = 20) {
    bool hover = inside(r, mx, my);
    fillRect(r, hover ? PALE_ROSE : bg);
    outlineRect(r, IVORY);
    TTF_Font* useFont = gFont;
    drawText(label, r.x + r.w / 2, r.y + r.h / 2, BURGUNDY, true, useFont);
}
void heading(const string& s, int w, int y = 55) {
    drawText(s, w / 2, y, IVORY, true, gTitleFont);
}
void infoLine(const string& s, int w, int y) {
    drawText(s, w / 2, y, IVORY, true, gFont);
}
string money(double v) {
    stringstream ss; ss << fixed << setprecision(2) << v; return ss.str();
}
string todayDate() {
    time_t now = time(nullptr);
    tm* t = localtime(&now);
    stringstream ss;
    ss << (t->tm_year + 1900) << "-" << setfill('0') << setw(2)
       << (t->tm_mon + 1) << "-" << setw(2) << t->tm_mday;
    return ss.str();
}
string thisMonth() { return todayDate().substr(0, 7); }

// ============================================================
// TIC-TAC-TOE MODULE
// ============================================================

char board[3][3];
char currentPlayer = 'X';
bool vsComputer = false, gameOver = false;
int difficulty = 1, moveCount = 0;
string gameMessage = "Player X's turn";

void resetGame() {
    for (int r=0;r<3;r++) for (int c=0;c<3;c++) board[r][c]=' ';
    currentPlayer='X'; gameOver=false; moveCount=0; gameMessage="Player X's turn";
}
bool freeCell(char b[3][3], int p) {
    if (p<1 || p>9) return false;
    return b[(p-1)/3][(p-1)%3]==' ';
}
char winnerOf(char b[3][3]) {
    for (int i=0;i<3;i++) {
        if (b[i][0]!=' ' && b[i][0]==b[i][1] && b[i][1]==b[i][2]) return b[i][0];
        if (b[0][i]!=' ' && b[0][i]==b[1][i] && b[1][i]==b[2][i]) return b[0][i];
    }
    if (b[0][0]!=' ' && b[0][0]==b[1][1] && b[1][1]==b[2][2]) return b[0][0];
    if (b[0][2]!=' ' && b[0][2]==b[1][1] && b[1][1]==b[2][0]) return b[0][2];
    return ' ';
}
int winningMove(char b[3][3], char mark) {
    for (int p=1;p<=9;p++) if (freeCell(b,p)) {
        int r=(p-1)/3,c=(p-1)%3; b[r][c]=mark;
        bool win=winnerOf(b)==mark; b[r][c]=' ';
        if (win) return p;
    }
    return 0;
}
int easyMove(char b[3][3]) {
    int a[9],n=0; for(int p=1;p<=9;p++) if(freeCell(b,p)) a[n++]=p;
    return n ? a[rand()%n] : 0;
}
int mediumMove(char b[3][3]) {
    int p=winningMove(b,'O'); if(p) return p;
    p=winningMove(b,'X'); if(p) return p;
    if(freeCell(b,5)) return 5;
    return easyMove(b);
}
int minimax(char b[3][3], bool maxTurn) {
    char w=winnerOf(b); if(w=='O') return 10; if(w=='X') return -10;
    bool any=false; for(int r=0;r<3;r++) for(int c=0;c<3;c++) if(b[r][c]==' ') any=true;
    if(!any) return 0;
    int best=maxTurn?-1000:1000;
    for(int r=0;r<3;r++) for(int c=0;c<3;c++) if(b[r][c]==' ') {
        b[r][c]=maxTurn?'O':'X'; int score=minimax(b,!maxTurn); b[r][c]=' ';
        best=maxTurn?max(best,score):min(best,score);
    }
    return best;
}
int hardMove(char b[3][3]) {
    int win=winningMove(b,'O'); if(win) return win;
    int best=-1000,choice=0;
    for(int r=0;r<3;r++) for(int c=0;c<3;c++) if(b[r][c]==' ') {
        b[r][c]='O'; int score=minimax(b,false); b[r][c]=' ';
        if(score>best) {best=score;choice=r*3+c+1;}
    }
    return choice;
}
void finishMove() {
    char w=winnerOf(board);
    if(w!=' ') {
        gameOver=true;
        gameMessage = vsComputer ? (w=='X'?"You win!":"Computer wins!") : string("Player ")+w+" wins!";
    } else if(moveCount==9) { gameOver=true; gameMessage="It's a draw!"; }
    else { currentPlayer=(currentPlayer=='X'?'O':'X');
        gameMessage=vsComputer && currentPlayer=='O'?"Computer is thinking...":string("Player ")+currentPlayer+"'s turn"; }
}
void playCell(int p) {
    if(gameOver || !freeCell(board,p)) return;
    board[(p-1)/3][(p-1)%3]=currentPlayer; moveCount++; finishMove();
    if(vsComputer && !gameOver && currentPlayer=='O') {
        int cp = difficulty==1?easyMove(board):(difficulty==2?mediumMove(board):hardMove(board));
        if(cp) { board[(cp-1)/3][(cp-1)%3]='O'; moveCount++; finishMove(); }
    }
}

// ============================================================
// QUIZ MODULE - original project questions and file format
// ============================================================

struct Question { string q, options[4]; int correct; };
const int QUESTION_COUNT=10;
Question cppQuestions[10] = {
 {"Which language is used to develop this project?",{"Python","C++","Java","HTML"},2},
 {"Which symbol ends a C++ statement?",{".",":",";",","},3},
 {"Which data type stores whole numbers?",{"int","float","double","string"},1},
 {"Which return type means a function returns nothing?",{"int","null","void","return"},3},
 {"Which structure stores multiple values of the same type?",{"Array","Function","Loop","Variable"},1},
 {"Which object is used to display output in C++?",{"cin","cout","getline","return"},2},
 {"Which loop always runs at least once?",{"for","while","do-while","if"},3},
 {"What is the index of the first element of an array?",{"0","1","-1","10"},1},
 {"Which keyword groups different data types together?",{"switch","struct","break","const"},2},
 {"Which keyword makes a value unchangeable?",{"static","void","new","const"},4}
};
Question generalQuestions[10] = {
 {"What is the largest ocean on Earth?",{"Atlantic","Indian","Arctic","Pacific"},4},
 {"Which planet is known as the Red Planet?",{"Venus","Mars","Jupiter","Mercury"},2},
 {"What is the capital city of Japan?",{"Seoul","Beijing","Tokyo","Bangkok"},3},
 {"How many continents are commonly recognized?",{"5","6","7","8"},3},
 {"Which gas do plants absorb from the atmosphere?",{"Oxygen","Carbon dioxide","Nitrogen","Hydrogen"},2},
 {"What is the chemical formula for water?",{"CO2","O2","H2O","NaCl"},3},
 {"Which is the largest mammal?",{"African elephant","Blue whale","Giraffe","Hippopotamus"},2},
 {"How many sides does a hexagon have?",{"5","6","7","8"},2},
 {"Which instrument is used to measure temperature?",{"Barometer","Thermometer","Compass","Ruler"},2},
 {"Which country is famous for the ancient pyramids of Giza?",{"Greece","Egypt","India","Mexico"},2}
};
Question quizQuestions[10];
int quizIndex=0, quizScore=0, selectedCategory=1;
string studentName="", quizCategory="C++ Programming", feedback="";
void saveQuiz() {
    ofstream f("quiz_scores.txt",ios::app);
    if(f) f<<studentName<<"|"<<quizScore<<"|"<<QUESTION_COUNT<<"|"<<quizCategory<<"\n";
}
void beginQuiz() {
    quizIndex=0; quizScore=0;
    Question* src=selectedCategory==1?cppQuestions:generalQuestions;
    quizCategory=selectedCategory==1?"C++ Programming":"General Knowledge";
    for(int i=0;i<10;i++) quizQuestions[i]=src[i];
    for(int i=9;i>0;i--) {int j=rand()%(i+1); Question t=quizQuestions[i];quizQuestions[i]=quizQuestions[j];quizQuestions[j]=t;}
}
void loadHistory(vector<string>& rows) {
    rows.clear(); ifstream f("quiz_scores.txt"); string line;
    while(getline(f,line)) {
        stringstream ss(line); string name,score,total,category;
        getline(ss,name,'|');getline(ss,score,'|');getline(ss,total,'|');getline(ss,category);
        if(!name.empty()&&!score.empty()&&!total.empty()) rows.push_back(name+"  |  "+score+"/"+total+"  |  "+category);
    }
}

// ============================================================
// BUDGET MODULE - same data files and record layout as console
// ============================================================

struct Transaction { string type; double amount; string description; string date; };
const int MAX_TRANSACTIONS=100;
Transaction transactions[MAX_TRANSACTIONS];
int transactionCount=0;
double monthlyLimit=0;
string budgetMonth="";
string budgetMessage="";

void loadBudget() {
    transactionCount=0;
    ifstream f("budget.txt"); string line;
    while(getline(f,line) && transactionCount<MAX_TRANSACTIONS) {
        stringstream ss(line); string type,amount,desc,date;
        getline(ss,type,'|');getline(ss,amount,'|');getline(ss,desc,'|');getline(ss,date,'|');
        stringstream as(amount); double a=0;
        if((type=="Income"||type=="Expense") && (as>>a) && a>0) {
            transactions[transactionCount++]={type,a,desc,date};
        }
    }
    ifstream b("monthly_budget.txt"); string m; double lim;
    if(b>>m>>lim && m==thisMonth() && lim>0) {budgetMonth=m;monthlyLimit=lim;}
    else {budgetMonth="";monthlyLimit=0;}
}
bool saveBudget() {
    ofstream f("budget.txt"); if(!f) return false;
    f<<fixed<<setprecision(2);
    for(int i=0;i<transactionCount;i++)
        f<<transactions[i].type<<"|"<<transactions[i].amount<<"|"<<transactions[i].description<<"|"<<transactions[i].date<<"\n";
    return true;
}
double totalType(const string& type) {
    double sum=0;for(int i=0;i<transactionCount;i++)if(transactions[i].type==type)sum+=transactions[i].amount;return sum;
}
double monthExpenses() {
    double sum=0;string m=thisMonth();
    for(int i=0;i<transactionCount;i++)
        if(transactions[i].type=="Expense"&&transactions[i].date.size()>=7&&transactions[i].date.substr(0,7)==m)sum+=transactions[i].amount;
    return sum;
}
void saveLimit() {
    ofstream f("monthly_budget.txt");
    if(f) f<<budgetMonth<<" "<<fixed<<setprecision(2)<<monthlyLimit<<"\n";
}

// ============================================================
// GUI STATE / INPUT FORM
// ============================================================

Screen screen=DASHBOARD;
int winW=900, winH=700, mouseX=-1, mouseY=-1;
string inputText="", inputLabel="", inputPurpose="";
int formType=0; // 1 income, 2 expense, 3 monthly limit, 4 student name
int formStage=1;
double pendingAmount=0;
string statusMessage="";
vector<string> historyRows;
int historyScroll=0;

SDL_Rect centeredRect(int y,int h,int wPercent=68,int maxW=540) {
    int w=min(winW*wPercent/100,maxW);
    return {(winW-w)/2,y,w,h};
}
void startForm(const string& label,const string& purpose,int type) {
    inputText="";inputLabel=label;inputPurpose=purpose;formType=type;
    formStage=1;pendingAmount=0;statusMessage="";
    screen=BUDGET_FORM;
    SDL_StartTextInput();
}
bool parsePositive(const string& s,double& value) {
    stringstream ss(s);char extra;
    return (ss>>value)&&!(ss>>extra)&&value>0&&value<=1000000000.0;
}
void submitForm() {
    if(formType==4) {
        if(inputText.find_first_not_of(" \\t")==string::npos) {statusMessage="Please enter your name.";return;}
        studentName=inputText; SDL_StopTextInput();beginQuiz();screen=QUIZ_QUESTION;return;
    }

    if(formType==1||formType==2) {
        if(formStage==1) {
            double amount=0;
            if(!parsePositive(inputText,amount)) {statusMessage="Enter a valid amount greater than zero.";return;}
            pendingAmount=amount;
            formStage=2;
            inputText="";
            inputLabel="Enter a short description for this transaction:";
            inputPurpose=formType==1?"ADD INCOME - DESCRIPTION":"ADD EXPENSE - DESCRIPTION";
            statusMessage="";
            return;
        }
        if(inputText.find_first_not_of(" \\t")==string::npos) {statusMessage="Please enter a description.";return;}
        if(transactionCount>=MAX_TRANSACTIONS) {statusMessage="Transaction storage is full.";return;}
        string desc=inputText;
        for(char& ch:desc) if(ch=='|') ch='/';
        transactions[transactionCount++]={formType==1?"Income":"Expense",pendingAmount,desc,todayDate()};
        if(saveBudget()) statusMessage="Transaction saved successfully.";
        else {transactionCount--;statusMessage="Could not save budget.txt.";}
        SDL_StopTextInput();screen=BUDGET_MENU;
        return;
    }

    if(formType==3) {
        double amount=0;
        if(!parsePositive(inputText,amount)) {statusMessage="Enter a valid amount greater than zero.";return;}
        monthlyLimit=amount;budgetMonth=thisMonth();saveLimit();
        statusMessage="Monthly spending limit saved.";
        SDL_StopTextInput();screen=BUDGET_MENU;
    }
}
void drawInputForm() {
    heading(inputPurpose,winW,70);
    infoLine(inputLabel,winW,170);
    SDL_Rect box=centeredRect(220,62,75,600);
    fillRect(box,IVORY);outlineRect(box,PALE_ROSE);
    drawText(inputText+"_",box.x+15,box.y+box.h/2,BURGUNDY,false);
    infoLine("Tap the field and type using the keyboard.",winW,315);
    if(formType==1||formType==2)
        infoLine(formStage==1?"First enter the amount.":"Now enter the transaction description.",winW,340);
    infoLine(statusMessage,winW,375);
    SDL_Rect save=centeredRect(430,55,40,250), cancel={winW/2-120,510,240,55};
    button(save,"Save",mouseX,mouseY);
    button(cancel,"Cancel",mouseX,mouseY);
}

// ============================================================
// DRAW SCREENS
// ============================================================

void drawDashboard() {
    heading("SGKBMS",winW,55);
    infoLine("Student Gaming, Knowledge and Budget Management System",winW,105);
    const char* labels[]={"Tic-Tac-Toe","Smart Quiz Challenge","Budget Management","Quiz Score History"};
    for(int i=0;i<4;i++) button(centeredRect(winH/4+i*(winH/10+15),winH/10),labels[i],mouseX,mouseY);
}
void drawTttMenu() {
    heading("TIC-TAC-TOE",winW,90);
    button(centeredRect(winH/3,58),"Start Game",mouseX,mouseY);
    button(centeredRect(winH/3+78,58),"How to Play",mouseX,mouseY);
    button(centeredRect(winH/3+156,58),"Back to Dashboard",mouseX,mouseY);
}
void drawMode() {
    heading("CHOOSE GAME MODE",winW,90);
    button(centeredRect(winH/3,58),"Two Players",mouseX,mouseY);
    button(centeredRect(winH/3+78,58),"Play Against Computer",mouseX,mouseY);
    button(centeredRect(winH/3+156,58),"Back",mouseX,mouseY);
}
void drawDifficulty() {
    heading("CHOOSE DIFFICULTY",winW,90);
    button(centeredRect(winH/4,55),"Easy",mouseX,mouseY);
    button(centeredRect(winH/4+70,55),"Medium",mouseX,mouseY);
    button(centeredRect(winH/4+140,55),"Hard",mouseX,mouseY);
    button(centeredRect(winH/4+210,55),"Back",mouseX,mouseY);
}
void drawGame() {
    heading("TIC-TAC-TOE",winW,45);
    infoLine(gameMessage,winW,100);
    int size=min(winW*65/100,winH*43/100),cell=size/3;
    int sx=(winW-size)/2,sy=winH/4;
    SDL_Rect area={sx,sy,size,size};fillRect(area,IVORY);
    SDL_SetRenderDrawColor(gRenderer,BURGUNDY.r,BURGUNDY.g,BURGUNDY.b,255);
    for(int i=1;i<3;i++){SDL_RenderDrawLine(gRenderer,sx+i*cell,sy,sx+i*cell,sy+size);SDL_RenderDrawLine(gRenderer,sx,sy+i*cell,sx+size,sy+i*cell);}
    for(int r=0;r<3;r++)for(int c=0;c<3;c++)if(board[r][c]!=' ')
        drawText(string(1,board[r][c]),sx+c*cell+cell/2,sy+r*cell+cell/2,BURGUNDY,true,gTitleFont);
    button({20,sy+size+22,(winW-60)/2,52},"Play Again",mouseX,mouseY);
    button({40+(winW-60)/2,sy+size+22,(winW-60)/2,52},"Back",mouseX,mouseY);
}
void drawHowTo() {
    heading("HOW TO PLAY",winW,75);
    const char* lines[]={"1. The game uses a 3 x 3 board.","2. Player X and Player O take turns.","3. Select an empty square to make a move.","4. Get three symbols in a row to win.","5. A full board without a winner is a draw."};
    for(int i=0;i<5;i++) infoLine(lines[i],winW,165+i*48);
    button(centeredRect(winH*4/5,55,40,250),"Back",mouseX,mouseY);
}
void drawQuizCategory() {
    heading("SMART QUIZ CHALLENGE",winW,85);
    infoLine("Choose a question category",winW,155);
    button(centeredRect(230,65),"C++ Programming",mouseX,mouseY);
    button(centeredRect(315,65),"General Knowledge",mouseX,mouseY);
    button(centeredRect(400,55,40,250),"Back",mouseX,mouseY);
}
void drawQuizQuestion() {
    heading("SMART QUIZ CHALLENGE",winW,55);
    infoLine(quizCategory+"  |  Question "+to_string(quizIndex+1)+" of 10",winW,115);
    drawText(quizQuestions[quizIndex].q,winW/2,190,IVORY,true,gFont);
    for(int i=0;i<4;i++) {
        SDL_Rect r=centeredRect(260+i*68,52,78,620);
        button(r,to_string(i+1)+". "+quizQuestions[quizIndex].options[i],mouseX,mouseY);
    }
    infoLine("Select one answer to continue.",winW,565);
}
void drawQuizResult() {
    heading("QUIZ RESULTS",winW,85);
    infoLine("Student: "+studentName,winW,170);
    infoLine("Category: "+quizCategory,winW,220);
    infoLine("Score: "+to_string(quizScore)+" / 10",winW,275);
    infoLine("Percentage: "+to_string(quizScore*10)+"%",winW,325);
    string msg=quizScore>=8?"Excellent performance!":(quizScore>=5?"Good effort. Keep practicing!":"Keep studying. You can improve!");
    infoLine(msg,winW,380);
    button(centeredRect(455,55,55,420),"Back to Quiz Menu",mouseX,mouseY);
    button(centeredRect(525,55,55,420),"Dashboard",mouseX,mouseY);
}
void drawHistory() {
    heading("QUIZ SCORE HISTORY",winW,65);
    if(historyRows.empty()) infoLine("No quiz results saved yet.",winW,160);
    else {
        int end=min((int)historyRows.size(),historyScroll+8);
        for(int i=historyScroll;i<end;i++) drawText(historyRows[i],winW/2,135+(i-historyScroll)*48,IVORY,true,gFont);
    }
    button({20,winH-85,150,50},"Previous",mouseX,mouseY);
    button({winW-170,winH-85,150,50},"Next",mouseX,mouseY);
    button({winW/2-100,winH-85,200,50},"Dashboard",mouseX,mouseY);
}
void drawBudgetMenu() {
    heading("STUDENT BUDGET MANAGEMENT",winW,65);
    const char* labels[]={"Add Income","Add Expense","Budget Summary","Transaction History","Set Monthly Spending Limit","View Monthly Budget","Monthly Report","Back to Dashboard"};
    for(int i=0;i<8;i++) button(centeredRect(125+i*65,52,75,600),labels[i],mouseX,mouseY);
}
void drawBudgetSummary() {
    heading("BUDGET SUMMARY",winW,85);
    double income=totalType("Income"),expense=totalType("Expense");
    infoLine("Total Income: "+money(income)+" ETB",winW,190);
    infoLine("Total Expenses: "+money(expense)+" ETB",winW,245);
    infoLine("Current Balance: "+money(income-expense)+" ETB",winW,300);
    button(centeredRect(430,55,40,250),"Back",mouseX,mouseY);
}
void drawTransactions() {
    heading("TRANSACTION HISTORY",winW,65);
    if(transactionCount==0) infoLine("No transactions recorded yet.",winW,160);
    for(int i=0;i<transactionCount && i<8;i++) {
        string line=to_string(i+1)+". "+transactions[i].type+" | "+money(transactions[i].amount)+" ETB | "+transactions[i].description+" | "+transactions[i].date;
        drawText(line,winW/2,130+i*48,IVORY,true,gFont);
    }
    button(centeredRect(winH-85,50,40,250),"Back",mouseX,mouseY);
}
void drawMonthlyBudget() {
    heading("MONTHLY BUDGET",winW,85);
    double spent=monthExpenses();
    infoLine("Month: "+thisMonth(),winW,170);
    if(monthlyLimit<=0) infoLine("Monthly spending limit: Not set",winW,230);
    else {
        infoLine("Spending limit: "+money(monthlyLimit)+" ETB",winW,225);
        infoLine("Spent this month: "+money(spent)+" ETB",winW,280);
        infoLine("Remaining: "+money(monthlyLimit-spent)+" ETB",winW,335);
        infoLine("Budget used: "+money(spent/monthlyLimit*100)+"%",winW,390);
    }
    button(centeredRect(490,55,40,250),"Back",mouseX,mouseY);
}
void drawMonthlyReport() {
    heading("MONTHLY REPORT",winW,85);
    double inc=0,exp=0;string m=thisMonth();
    for(int i=0;i<transactionCount;i++) if(transactions[i].date.size()>=7&&transactions[i].date.substr(0,7)==m) {
        if(transactions[i].type=="Income")inc+=transactions[i].amount;else exp+=transactions[i].amount;
    }
    infoLine("Month: "+m,winW,170);
    infoLine("Income: "+money(inc)+" ETB",winW,230);
    infoLine("Expenses: "+money(exp)+" ETB",winW,285);
    infoLine("Balance: "+money(inc-exp)+" ETB",winW,340);
    button(centeredRect(450,55,40,250),"Back",mouseX,mouseY);
}

// ============================================================
// MAIN
// ============================================================

int main(int argc,char* argv[]) {
    (void)argc; (void)argv;
    srand((unsigned int)time(nullptr));
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS,"0");

    if(SDL_Init(SDL_INIT_VIDEO)!=0) { cout<<"SDL init error: "<<SDL_GetError()<<endl; return 1; }
    if(TTF_Init()==-1) { cout<<"TTF init error: "<<TTF_GetError()<<endl; SDL_Quit(); return 1; }

    SDL_Window* window=SDL_CreateWindow("SGKBMS - Student Gaming, Knowledge and Budget Management System",
        SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,900,700,SDL_WINDOW_SHOWN|SDL_WINDOW_RESIZABLE);
    if(!window) {cout<<"Window error: "<<SDL_GetError()<<endl;TTF_Quit();SDL_Quit();return 1;}

    gRenderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
    if(!gRenderer) gRenderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);
    if(!gRenderer) {cout<<"Renderer error: "<<SDL_GetError()<<endl;SDL_DestroyWindow(window);TTF_Quit();SDL_Quit();return 1;}

    // Cxxdroid font test confirmed this path works on your device.
    gTitleFont=TTF_OpenFont("/system/fonts/Roboto-Regular.ttf",30);
    gFont=TTF_OpenFont("/system/fonts/Roboto-Regular.ttf",19);
    if(!gTitleFont||!gFont) {
        cout<<"Font error: "<<TTF_GetError()<<endl;
        if(gTitleFont)TTF_CloseFont(gTitleFont);if(gFont)TTF_CloseFont(gFont);
        SDL_DestroyRenderer(gRenderer);SDL_DestroyWindow(window);TTF_Quit();SDL_Quit();return 1;
    }

    loadBudget();
    bool running=true;
    SDL_Event e;
    while(running) {
        SDL_GetRendererOutputSize(gRenderer,&winW,&winH);
        if(winW<320)winW=320;if(winH<400)winH=400;

        while(SDL_PollEvent(&e)) {
            int x=0,y=0;bool click=false;
            if(e.type==SDL_QUIT) running=false;
            else if(e.type==SDL_MOUSEMOTION){mouseX=e.motion.x;mouseY=e.motion.y;}
            else if(e.type==SDL_MOUSEBUTTONDOWN&&e.button.button==SDL_BUTTON_LEFT){x=e.button.x;y=e.button.y;click=true;}
            else if(e.type==SDL_FINGERDOWN){x=(int)(e.tfinger.x*winW);y=(int)(e.tfinger.y*winH);mouseX=x;mouseY=y;click=true;}
            else if(e.type==SDL_TEXTINPUT && screen==BUDGET_FORM) {inputText+=e.text.text;}
            else if(e.type==SDL_KEYDOWN && screen==BUDGET_FORM) {
                if(e.key.keysym.sym==SDLK_BACKSPACE&&!inputText.empty())inputText.pop_back();
                else if(e.key.keysym.sym==SDLK_RETURN)submitForm();
            }
            if(!click)continue;

            if(screen==DASHBOARD) {
                int y0=winH/4,h=winH/10;
                if(inside(centeredRect(y0,h),x,y))screen=TTT_MENU;
                else if(inside(centeredRect(y0+h+15,h),x,y))screen=QUIZ_CATEGORY;
                else if(inside(centeredRect(y0+2*(h+15),h),x,y)){loadBudget();screen=BUDGET_MENU;}
                else if(inside(centeredRect(y0+3*(h+15),h),x,y)){loadHistory(historyRows);historyScroll=0;screen=QUIZ_HISTORY;}
            }
            else if(screen==TTT_MENU) {
                if(inside(centeredRect(winH/3,58),x,y))screen=MODE_SCREEN;
                else if(inside(centeredRect(winH/3+78,58),x,y))screen=HOW_TO_PLAY;
                else if(inside(centeredRect(winH/3+156,58),x,y))screen=DASHBOARD;
            }
            else if(screen==MODE_SCREEN) {
                if(inside(centeredRect(winH/3,58),x,y)){vsComputer=false;resetGame();screen=TTT_GAME;}
                else if(inside(centeredRect(winH/3+78,58),x,y))screen=DIFFICULTY_SCREEN;
                else if(inside(centeredRect(winH/3+156,58),x,y))screen=TTT_MENU;
            }
            else if(screen==DIFFICULTY_SCREEN) {
                if(inside(centeredRect(winH/4,55),x,y)){difficulty=1;vsComputer=true;resetGame();screen=TTT_GAME;}
                else if(inside(centeredRect(winH/4+70,55),x,y)){difficulty=2;vsComputer=true;resetGame();screen=TTT_GAME;}
                else if(inside(centeredRect(winH/4+140,55),x,y)){difficulty=3;vsComputer=true;resetGame();screen=TTT_GAME;}
                else if(inside(centeredRect(winH/4+210,55),x,y))screen=MODE_SCREEN;
            }
            else if(screen==HOW_TO_PLAY) {
                if(inside(centeredRect(winH*4/5,55,40,250),x,y))screen=TTT_MENU;
            }
            else if(screen==TTT_GAME) {
                int size=min(winW*65/100,winH*43/100),cell=size/3,sx=(winW-size)/2,sy=winH/4;
                SDL_Rect again={20,sy+size+22,(winW-60)/2,52};
                SDL_Rect back={40+(winW-60)/2,sy+size+22,(winW-60)/2,52};
                if(inside(again,x,y))resetGame();
                else if(inside(back,x,y))screen=TTT_MENU;
                else if(x>=sx&&x<sx+size&&y>=sy&&y<sy+size&&!gameOver) {
                    int p=((y-sy)/cell)*3+(x-sx)/cell+1;playCell(p);
                }
            }
            else if(screen==QUIZ_CATEGORY) {
                if(inside(centeredRect(230,65),x,y)){selectedCategory=1;quizCategory="C++ Programming";startForm("Enter your name","QUIZ PLAYER NAME",4);}
                else if(inside(centeredRect(315,65),x,y)){selectedCategory=2;quizCategory="General Knowledge";startForm("Enter your name","QUIZ PLAYER NAME",4);}
                else if(inside(centeredRect(400,55,40,250),x,y))screen=DASHBOARD;
            }
            else if(screen==QUIZ_QUESTION) {
                for(int i=0;i<4;i++) if(inside(centeredRect(260+i*68,52,78,620),x,y)) {
                    if(i+1==quizQuestions[quizIndex].correct)quizScore++;
                    quizIndex++;
                    if(quizIndex>=10){saveQuiz();screen=QUIZ_RESULT;}
                }
            }
            else if(screen==QUIZ_RESULT) {
                if(inside(centeredRect(455,55,55,420),x,y))screen=QUIZ_CATEGORY;
                else if(inside(centeredRect(525,55,55,420),x,y))screen=DASHBOARD;
            }
            else if(screen==QUIZ_HISTORY) {
                if(inside({20,winH-85,150,50},x,y))historyScroll=max(0,historyScroll-8);
                else if(inside({winW-170,winH-85,150,50},x,y))historyScroll=min(max(0,(int)historyRows.size()-8),historyScroll+8);
                else if(inside({winW/2-100,winH-85,200,50},x,y))screen=DASHBOARD;
            }
            else if(screen==BUDGET_MENU) {
                int y0=125,h=52;
                if(inside(centeredRect(y0,h,75,600),x,y))startForm("Income description / amount","ADD INCOME - enter amount (ETB)",1);
                else if(inside(centeredRect(y0+65,h,75,600),x,y))startForm("Expense description / amount","ADD EXPENSE - enter amount (ETB)",2);
                else if(inside(centeredRect(y0+130,h,75,600),x,y))screen=BUDGET_SUMMARY;
                else if(inside(centeredRect(y0+195,h,75,600),x,y))screen=BUDGET_TRANSACTIONS;
                else if(inside(centeredRect(y0+260,h,75,600),x,y))startForm("Monthly spending limit (ETB)","SET MONTHLY SPENDING LIMIT",3);
                else if(inside(centeredRect(y0+325,h,75,600),x,y))screen=MONTHLY_BUDGET;
                else if(inside(centeredRect(y0+390,h,75,600),x,y))screen=MONTHLY_REPORT;
                else if(inside(centeredRect(y0+455,h,75,600),x,y))screen=DASHBOARD;
            }
            else if(screen==BUDGET_FORM) {
                if(inside(centeredRect(430,55,40,250),x,y))submitForm();
                else if(inside({winW/2-120,510,240,55},x,y)){SDL_StopTextInput();screen=BUDGET_MENU;}
            }
            else if(screen==BUDGET_SUMMARY) {
                if(inside(centeredRect(430,55,40,250),x,y))screen=BUDGET_MENU;
            }
            else if(screen==BUDGET_TRANSACTIONS) {
                if(inside(centeredRect(winH-85,50,40,250),x,y))screen=BUDGET_MENU;
            }
            else if(screen==MONTHLY_BUDGET) {
                if(inside(centeredRect(490,55,40,250),x,y))screen=BUDGET_MENU;
            }
            else if(screen==MONTHLY_REPORT) {
                if(inside(centeredRect(450,55,40,250),x,y))screen=BUDGET_MENU;
            }
        }

        SDL_SetRenderDrawColor(gRenderer,BURGUNDY.r,BURGUNDY.g,BURGUNDY.b,255);
        SDL_RenderClear(gRenderer);
        switch(screen) {
            case DASHBOARD: drawDashboard(); break;
            case TTT_MENU: drawTttMenu(); break;
            case MODE_SCREEN: drawMode(); break;
            case DIFFICULTY_SCREEN: drawDifficulty(); break;
            case TTT_GAME: drawGame(); break;
            case HOW_TO_PLAY: drawHowTo(); break;
            case QUIZ_CATEGORY: drawQuizCategory(); break;
            case QUIZ_NAME:
            case BUDGET_FORM: drawInputForm(); break;
            case QUIZ_QUESTION: drawQuizQuestion(); break;
            case QUIZ_RESULT: drawQuizResult(); break;
            case QUIZ_HISTORY: drawHistory(); break;
            case BUDGET_MENU: drawBudgetMenu(); break;
            case BUDGET_SUMMARY: drawBudgetSummary(); break;
            case BUDGET_TRANSACTIONS: drawTransactions(); break;
            case MONTHLY_BUDGET: drawMonthlyBudget(); break;
            case MONTHLY_REPORT: drawMonthlyReport(); break;
        }
        SDL_RenderPresent(gRenderer);
        SDL_Delay(16);
    }

    SDL_StopTextInput();
    TTF_CloseFont(gTitleFont); TTF_CloseFont(gFont);
    SDL_DestroyRenderer(gRenderer); SDL_DestroyWindow(window);
    TTF_Quit(); SDL_Quit();
    return 0;
}
