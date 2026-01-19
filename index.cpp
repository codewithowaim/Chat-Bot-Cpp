#include <iostream>
#include <string>
#include <cctype>
#include <ctime>
#include <cmath>
#include <fstream>
#include <thread>
#include <chrono>

using namespace std;

string currentUser;
bool user = false;
int userChoice;

void registerUser();
void loginUser();
void printDateTime();
void calculator();
void basicOperations();
void trignometricCal(int &choice, float &value);
void ticTacToe();
void displayBoard();
char checkWinner(char b[3][3]);
char board[3][3] = {{'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}};
void chat();

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void delay(int ms = 700) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

void pauseAndReturn() {
    cout << "\n\nPress ENTER to return to Home...";
    cin.ignore();
    cin.get();
}


int main()
{
    clearScreen();
    cout << "Have an account, then press 1 \t If not, press 2 \n press: ";
    cin >> userChoice;

    switch (userChoice)
    {
    case 1:
        loginUser();
        break;
    case 2:
        registerUser();
        break;
    default:
        cout << "Please select one of the above options";
        return 0;
    }

    delay();

    while (user)
    {
        clearScreen();
        cout << "BeRozgar here! Your 24/7 helper!\n";
        cout << "Hi " << currentUser << "! How can I help you \n\n";

        cout << "1. Wanna play game\n";
        cout << "2. Wanna calculate something\n";
        cout << "3. Wanna know today's date and time\n";
        cout << "4. Just wanna have some chat\n";
        cout << "5. Exit\n\n";
        cout << "Select one of the above options: ";

        cin >> userChoice;
        clearScreen();

        switch (userChoice)
        {
        case 1:
            ticTacToe();
            pauseAndReturn();
            break;

        case 2:
            calculator();
            pauseAndReturn();
            break;

        case 3:
            printDateTime();
            pauseAndReturn();
            break;

        case 4:
            chat();
            pauseAndReturn();
            break;

        case 5:
            cout << "Goodbye!";
            delay();
            return 0;

        default:
            cout << "Please select one of the above options";
            delay();
        }
    }
    return 0;
}


void registerUser()
{
    clearScreen();
    string userName, email, password;
    ofstream file("register.txt", ios::app);
    cin.ignore();
    cout << "=== Register === \n";
    cout << "Enter your firstName: ";
    getline(cin, userName);
    cout << "Enter your email: ";
    getline(cin, email);
    cout << "Enter your password: ";
    getline(cin, password);

    file << userName << " " << email << " " << password << "\n";
    file.close();
    currentUser = userName;
    user = true;
    cout << "==== Registration Successfull ====\n";
}
void loginUser()
{
    clearScreen();
    string loginEmail, loginPassword;
    string userName, email, password;
    ifstream file("register.txt");
    cin.ignore();
    cout << "=== Login === \n";

    cout << "Enter your email: ";
    getline(cin, loginEmail);
    cout << "Enter your password: ";
    getline(cin, loginPassword);
    while (file >> userName >> email >> password) // running through each line and saving the values respectively
    {
        if (loginEmail == email && loginPassword == password)
        {

            currentUser = userName;
            user = true;
            cout << "=== Login Successful === \n";
            break;
        }
    }
    if (!user) // if placed as an else statement in while loop it runs according to the total lines in files
    {
        cout << "=== Invalid Credentials === \n";
    }

    file.close();
}
void printDateTime()
{
    clearScreen();
    time_t currentTime = time(0);             // get current time. this time is computer coded
    string convertedDT = ctime(&currentTime); // covert time into readable single string
    string date, day, timeStr;                   // time_t is data type uses for time related function

    timeStr = convertedDT.substr(11, 8);
    date = convertedDT.substr(8, 3) + convertedDT.substr(4, 4) + convertedDT.substr(20, 4);
    day = convertedDT.substr(0, 3) + "day"; 
    cout << "Time: " << timeStr << endl;
    cout << "Date: " << date << endl;
    cout << "Day: " << day << endl;
}
void calculator()
{
    clearScreen();
    cout << "What you wanna calculate " << currentUser << "!\n";
    cout << "1. Wanna perform basic operations\n";
    cout << "2. Wanna know square root\n";
    cout << "3. Wanna calculate power of value\n";
    cout << "4. Wanna solve trignometric functions\n";
    cout << "5. Wanna know natural log\n";
    cout << "6. Wanna know log10(x)\n";
    cout << "7. Wanna know absolute value\n";
    cout << "8. Wanna know the round off value\n";
    cout << "Select one the above options: ";
    cin >> userChoice;
    float num1 = 0.0;
    int num2;
    switch (userChoice)
    {

    case 1:
        basicOperations();
        
        break;
    case 2:
        cout << "Enter value for finding sqrt: ";
        cin >> num1;
        cout << "Answer is: " << sqrt(num1) << "\n";
        break;
    case 3:
        cout << "Enter the number: ";
        cin >> num1;
        cout << "Enter the power: ";
        cin >> num2;
        cout << "Answer is: " << pow(num1, num2) << "\n";

        break;

    case 4:
        cout << "1. Cos()\n";
        cout << "2. Sin()\n";
        cout << "3. Tan()\n";
        cout << "4. Sec()\n";
        cout << "5. Cosec()\n";
        cout << "6. Cot()\n";
        cout << "Enter which trignometric function you want to use: ";
        cin >> userChoice;
        cout << "Enter your Value: ";
        cin >> num1;
        trignometricCal(userChoice, num1);
        break;

    case 5:
        cout << "Enter value for finding natural log: ";
        cin >> num1;
        cout << "Answer is: " << log(num1) << "\n";
        break;

    case 6:
        cout << "Enter value for finding base 10 log: ";
        cin >> num1;
        cout << "Answer is: " << log10(num1) << "\n";
        break;
    case 7:
        cout << "Enter number for finding absolute value: ";
        cin >> num1;
        cout << "Answer is: " << abs(num1) << "\n";
        break;
    case 8: {  /* {} brackets are used here to create a seprate block to create new variable. You cannot create new variables inside a case,
                because the switch cannot “jump into” a place where a new variable is created.*/
        cout<<"Enter number for rounding off: ";
        cin>>num1;
        cout<<"Enter number to how many digits you want to your value to round off: ";
        cin>>num2;
        double digit = pow(10, num2); /*digit here is a new variable. If i make it before the switch it will take memory 
                                        but here it only initialize when the 8 case is true*/
        cout<<"Your answer is: "<< round(num1*digit)/digit;
        break;
    }
    default:
        cout << "Please select one of the above options";
    }
}
void basicOperations()
{
    clearScreen();
    cout << "Enter total values you want to calculate: ";
    int totalValues;
    cin >> totalValues;
    double ans = 0.0;
    double num;
    char oper;
    cout << "Enter Value 1: ";
    cin >> ans;
    for (int i = 2; i <= totalValues; i++)
    {
        cout << "Enter operator: \n";
        cin >> oper;
        cout << "Enter Value " << i << ": ";
        cin >> num;

        switch (oper)
        {
        case '+':
            ans += num;
            break;
        case '-':
            ans -= num;
            break;
        case '*':
            ans *= num;
            break;
        case '/':
            ans /= num;
            break;
        case '%':
            ans = (int)ans % (int)num;
            break;
        default:
            cout << "Invalid Operation\n";
            break;
        }
    }
    cout << "Final Answer: " << ans;
}
void trignometricCal(int &choice, float &value)

{
    clearScreen();
    int givUnit;
    cout << "Is your value in:\n1. Degree \n2. Radian \nChoose one option: ";
    cin >> givUnit;
    double radVal;

    if (givUnit == 1)
        radVal = value * (3.1412 / 180.0);
    else
        radVal = value;

    double Ans;

    switch (choice)
    {
    case 1:
        Ans = cos(radVal);
        break;
    case 2:
        Ans = sin(radVal);
        break;
    case 3:
        Ans = tan(radVal);
        break;
    case 4:
        Ans = 1 / cos(radVal);
        break;
    case 5:
        Ans = 1 / sin(radVal);
        break;
    case 6:
        Ans = 1 / tan(radVal);
        break;
    default:
        cout << "Invalid option.";
        return;
    }
    cout << "Your Answer is: " << Ans << "\n";
}
void ticTacToe()
{
    clearScreen();
    char turn = 'O';
    int turnCount = 1;
    int choice;
    cout << "\t\tTic Tac Toe Game\n";
    cout << "\tPlayer1 [X]\n\tPlayer2 [O]\n\n";

    displayBoard();
    for (int i = 0; i < 9; i++)
    {
        turn = (turn == 'X') ? 'O' : 'X';
        cout << ((turn == 'X') ? "Player1[X] turns: " : "Player2 [O] turns: ");

        if (!(cin >> choice) || choice < 1 || choice > 9) //!(cin >> choice) If the user enters a non-integer (like 'a'), cin fails and sets the failbit.So this condition get true if cin failed if not it works like normal cin
        {
            cin.clear(); // Clear the fail state so cin can be used again
            cin.ignore(1000, '\n'); //Remove the invalid input from the buffer
            cout << "Invalid choice!\n";
            i--;
            turn = (turn == 'X') ? 'O' : 'X';
            continue;
        }
        cout << endl;

        switch (choice)
        {
        case 1:
            if (board[0][0] == 'X' || board[0][0] == 'O')
            {
                cout << "Position already taken!\n";
                i--;
                continue;
            }
            board[0][0] = turn;
            break;
        case 2:
            if (board[0][1] == 'X' || board[0][1] == 'O')
            {
                cout << "Position already taken!\n";
                i--;
                continue;
            }
            board[0][1] = turn;
            break;
        case 3:
            if (board[0][2] == 'X' || board[0][2] == 'O')
            {
                cout << "Position already taken!\n";
                i--;
                continue;
            }
            board[0][2] = turn;
            break;
        case 4:
            if (board[1][0] == 'X' || board[1][0] == 'O')
            {
                cout << "Position already taken!\n";
                i--;
                continue;
            }
            board[1][0] = turn;
            break;
        case 5:
            if (board[1][1] == 'X' || board[1][1] == 'O')
            {
                cout << "Position already taken!\n";
                i--;
                continue;
            }
            board[1][1] = turn;
            break;
        case 6:
            if (board[1][2] == 'X' || board[1][2] == 'O')
            {
                cout << "Position already taken!\n";
                i--;
                continue;
            }
            board[1][2] = turn;
            break;
        case 7:
            if (board[2][0] == 'X' || board[2][0] == 'O')
            {
                cout << "Position already taken!\n";
                i--;
                continue;
            }
            board[2][0] = turn;
            break;
        case 8:
            if (board[2][1] == 'X' || board[2][1] == 'O')
            {
                cout << "Position already taken!\n";
                i--;
                continue;
            }
            board[2][1] = turn;
            break;
        case 9:
            if (board[2][2] == 'X' || board[2][2] == 'O')
            {
                cout << "Position already taken!\n";
                i--;
                continue;
            }
            board[2][2] = turn;
            break;

        default:
            cout << "Invalid Choice";
        }

        displayBoard();
        cout << ++turnCount << endl;
        char result = checkWinner(board);
        if (result == 'X' || result == 'O')
        {
            cout << "\nPlayer [" << result << "] Wins!";
            break;
        }
        if (i == 8 && result == 'N')
        {
            cout << "Game Draw! No one Wins!";
        }
    }
}
void displayBoard()
{
    clearScreen();
    cout << "\t\t    |     |     \n";
    cout << "\t\t  " << board[0][0] << " |  " << board[0][1] << "  |  " << board[0][2] << "  \n";
    cout << "\t\t____|_____|_____\n";
    cout << "\t\t    |     |     \n";
    cout << "\t\t  " << board[1][0] << " |  " << board[1][1] << "  |  " << board[1][2] << "  \n";
    cout << "\t\t____|_____|_____\n";
    cout << "\t\t    |     |     \n";
    cout << "\t\t  " << board[2][0] << " |  " << board[2][1] << "  |  " << board[2][2] << "  \n";
    cout << "\t\t    |     |     \n";
}
char checkWinner(char b[3][3])
{
    for (int i = 0; i < 3; i++)
    {
        if (b[i][0] == b[i][1] && b[i][1] == b[i][2] && (b[i][0] == 'X' || b[i][0] == 'O'))
        {
            return b[i][0];
        }
    }
    for (int j = 0; j < 3; j++)
    {
        if (b[0][j] == b[1][j] && b[1][j] == b[2][j] && (b[0][j] == 'X' || b[0][j] == 'O'))
        {
            return b[0][j];
        }
    }
    if (b[0][0] == b[1][1] && b[1][1] == b[2][2] && (b[0][0] == 'X' || b[0][0] == 'O'))
    {

        return b[0][0];
    }

    if (b[0][2] == b[1][1] && b[1][1] == b[2][0] && (b[0][2] == 'X' || b[0][2] == 'O'))
    {
        return b[0][2];
    }

    return 'N';
}
void chat()
{
    clearScreen();
    string userInput;
    string line;

    cout << "Hi"<<currentUser<<"! What you wanna talk about: \n";
    cout << "type 'bye' to exit\n";

    cin.clear();
    cin.ignore(1000,'\n');
    while (true)
    {
        cout << "\nYou: ";
        getline(cin, userInput); 

        for (int i = 0; i < userInput.length(); i++){
            userInput[i] = tolower(userInput[i]);
        }
        if (userInput == "bye")
        {
            cout << "Bot: Goodbye! Have a nice day!" << endl;
            break;
        }

        ifstream file("replies.txt");
        if (!file.is_open())
        {
            cout << "Cannot open replies.txt\n";
            return;
        }

        bool found = false;

        while (getline(file, line))
        {
            int posOfTrigger = line.find('|');
            
            string trigger = line.substr(0, posOfTrigger);
            string reply = line.substr(posOfTrigger + 1);
            while (!trigger.empty() && trigger[0] == ' ') {
                trigger = trigger.substr(1);
            }
            for (int i = 0; i < trigger.length(); i++){
                trigger[i] = tolower(trigger[i]);
            }
            if (userInput.find(trigger) != string::npos)
            {
                cout <<"bot:" << reply << endl;
                found = true;
                break;
            }
            
        }

        file.close();

        if (!found)
        {
            cout << "Sorry, I don't understand yet." << endl;
        }
    }
}