#include<iostream>
using namespace std;


const int Max_Row = 6;
const int Max_Column = 7;
char board[Max_Row][Max_Column];
int choice;
string player1;
string player2;
int curentplayer;
string currentPlayerName = "";
int columnSelected = 0;
bool isWon = false;
bool isDraw = false;
bool gameOver = false;
 
void displayBoard(){
    for(int i=0; i<6;i++){
        cout<<"|";
        for(int j=0; j<7; j++){
            cout<<board[i][j];
            cout<<"|";
        }
        cout<<endl;
    }
}
 
void initializeBoard(){
    for(int i=0; i<6;i++){
        for(int j=0; j<7; j++){
            board[i][j] = '.';
        }
    }
    displayBoard();
}

int whoGoesFirst(){
    int choice;
    cout<<"________which player goes first(1 or 2)__________ : ";
    cin>>choice;
    while(choice != 1 && choice != 2){
       cout<<"_________Invalid Selection!! Please select 1 OR 2___________ : ";
       cin>>choice;
    }
    return choice;
}

void validColumn(){
    while(columnSelected < 1 || columnSelected > Max_Column){
        cout<<"_____________Invalid Column!! Please select Column from 1 to__________ "<< Max_Column<<" : ";
        cin>>columnSelected;
     }
}

bool CheckConnects(int Row, int Col, char Color){ 
    // Check Horizontal
    int count = 0;
    for(int i = Col - 3; i <= Col+3 && i < Max_Column; i++){
        if(i < 0) { 
        	continue;	
		}
        if(board[Row][i] == Color) count++;
        else count = 0;
        if(count == 4) return true; // 4 Horizontal Connect found
    }
    // Check Vertical
    count = 0;
    for(int i = Row - 3; i <= Row+3 && i < Max_Row; i++){
        if(i < 0) continue;
        if(board[i][Col] == Color) count++;
        else count = 0;
        if(count == 4) return true; // 4 Vertical Connect found
    }
    // Check Diagonal Left to right
    count = 0;
    for(int d = -3; d <= 3; d++) {
        int i = Row + d;
        int j = Col + d;
        if(i < 0 || i >= Max_Row || j < 0 || j >= Max_Column) continue;
        if(board[i][j] == Color) count++;
        else count = 0;
        if(count == 4) return true;
    }
    // Check Diagonal Right to Left
    count = 0;
    for(int d = -3; d <= 3; d++) {
        int i = Row + d;
        int j = Col - d;
        if(i < 0 || i >= Max_Row || j < 0 || j >= Max_Column) continue;
        if(board[i][j] == Color) count++;
        else count = 0;
        if(count == 4) return true;
    }
    return false; //No Winner Found
}
void CheckDraw(){
    for(int i = 0; i < Max_Column; i++){
        if(board[0][i] == '.'){  
            gameOver = false;    
            return;              
        }
    }
   
    gameOver = true;
    isDraw = true;
    cout << "_____________________________Game Draw!____________________________" << endl;
}

void drop_peice(){
    while(board[0][columnSelected - 1] != '.')
    {
        displayBoard();
        cout<<"Invalid Column Selection!! Column:"<< columnSelected  <<" Is full. Select a valid column: ";
        cin>>columnSelected;
        validColumn();
    }
    for(int i = Max_Row - 1; i >= 0; i--){
        if(board[i][columnSelected - 1] == '.')
        {
            if(curentplayer == 1)
            {
                board[i][columnSelected - 1]= 'R';
            }
            else if(curentplayer == 2)
            {
                board[i][columnSelected - 1]= 'Y';
            }
            isWon = CheckConnects(i, columnSelected - 1, board[i][columnSelected - 1]);
            if(!isWon){
                CheckDraw();
            }  
            else{
                gameOver = true;
                cout << currentPlayerName << " ____________Won_____________" << endl;
                cout << "_________________Game Over_______________________" << endl;
            }
            break;
        }
    }
}

int main(){
	cout<<"_____________________CONNECT FOUR___________________________ "<<endl;
	cout<<"______________________GAME START____________________________"<<endl;
    initializeBoard();
    cout<<"Dear, user enter the name of player 1 : " ;
    cin>>player1;
    cout<<"Dear, user enter the name of player 2 : ";
    cin>>player2;
    choice = whoGoesFirst();
    curentplayer = choice;
    if(choice==1){
        cout<<player1 << " goes first "<<endl;
        currentPlayerName = player1;
    }
    else if (choice == 2){
        cout<< player2 << " goes first "<<endl;
        currentPlayerName = player2;
    }
    
    while(!gameOver){
        cout<< currentPlayerName << " Select column from 1 to "<< Max_Column<<":";
        cin>>columnSelected;
        validColumn();
        drop_peice();
        displayBoard();
        if(!gameOver){
            if(curentplayer == 1){
                curentplayer = 2;
                currentPlayerName = player2;
            }
            else if(curentplayer == 2){
                curentplayer = 1;
                currentPlayerName = player1;
            }
        }
    }
}
 