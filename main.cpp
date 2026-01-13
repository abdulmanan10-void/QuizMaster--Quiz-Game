#include<iostream>
#include<fstream>
#include<cstdlib>
#include<string>
#include<ctime>
#include<windows.h>
#include<conio.h>
#include<algorithm>
using namespace std;

void difficulty(int& diff);
void file(string& fname, int dlevel);
int calculateScore(int isCorrect, int isUnanswered, int dlevel, int& streak);
void saveHighScore(int score, string& name);
void displayHighScores();
void saveQuizLog(string playerName, int correctCount, int wrongCount, int totalScore);
void categories()
{
    string type;
    int option;
    cout << "========================" << endl;
    cout << "    Select Category " << endl;
    cout << "========================" << endl << endl;
    cout << "1. Science \n2. Computer \n3. Sports \n4. History \n5. IQ/Logic" << endl << endl;
    cout << "Please select an option (1-5): ";
    cin >> option;

    while (option < 1 || option > 5)
    {
        cout << "Invalid Input! \nPlease select an option (1-5): ";
        cin >> option;
    }
    int diff = 0;

    switch (option)
    {
    case 1:
        type = "science.txt";
        break;
    case 2:
        type = "computer.txt";
        break;
    case 3:
        type = "sports.txt";
        break;
    case 4:
        type = "history.txt";
        break;
    default:
        type = "iq.txt";
        break;
    }
    system("cls");
    difficulty(diff);
    file(type, diff);
}

int main()
{
    bool Continue = true;
    int choice = 0;

    while (Continue)
    {
        cout << "=========================" << endl;
        cout << "  Welcome to QuizMaster " << endl;
        cout << "=========================" << endl << endl;
        cout << "1. START QUIZ" << endl;
        cout << "2. VIEW HIGH SCORE" << endl;
        cout << "3. EXIT GAME" << endl << endl;
        cout << "Please select an option (1-3): ";
        cin >> choice;

        while (choice < 1 || choice > 3)
        {
            cout << "Invalid Input! \nPlease select an option (1-3): ";
            cin >> choice;
        }

        switch (choice)
        {
        case 1:
            system("cls");
            categories();
            break;
        case 2:
            system("cls");
            displayHighScores();
            break;
        default:
            system("cls");
            cout << "===================" << endl;
            cout << "     Exit Game    " << endl;
            cout << "===================" << endl << endl;

            char exitChoice;
            cout << "Are you sure you want to exit? (Y/N): ";
            cin >> exitChoice;

            if (exitChoice == 'Y' || exitChoice == 'y')
            {
                cout << "\nThank you for playing QuizMaster! Goodbye!" << endl;
                Continue = false;
            }
            else
            {
                system("cls");
            }
            break;
        }
    }
    cout << endl;
    system("pause");
    return 0;
}

void difficulty(int& diff)
{
    cout << "========================" << endl;
    cout << "    Select Difficulty " << endl;
    cout << "========================" << endl << endl;
    cout << "1. Easy \n2. Medium \n3. Hard" << endl << endl;
    cout << "Please select an option (1-3): ";
    cin >> diff;

    while (diff < 1 || diff > 3)
    {
        cout << "Invalid Input! \nPlease select an option (1-3): ";
        cin >> diff;
    }
}

void file(string& fname, int dlevel)
{
    const int linesPerQuestion = 6;
    const int totalQuestions = 45;

    string allLines[totalQuestions * linesPerQuestion];
    int count = 0;

    ifstream fin(fname);
    while (count < totalQuestions * linesPerQuestion && getline(fin, allLines[count]))
    {
        count++;
    }
    fin.close();

    int startQ = (dlevel - 1) * 15;
    int endQ = startQ + 15;

    bool used[15] = { false };
    srand(static_cast<unsigned int>(time(0)));
    int totalScore = 0;
    int streak = 0;
    int correctCount = 0;
    int wrongCount = 0;

    string wrongQs[10], wrongOp1[10], wrongOp2[10], wrongOp3[10], wrongOp4[10];
    int wrongAns[10], wrongCountIndex = 0;

    bool lifeline5050 = false;
    bool lifelineSkip = false;
    bool lifelineReplace = false;
    bool lifelineExtraTime = false;


    for (int i = 1; i <= 10; i++)
    {
        int randomIndex;
        do
        {
            randomIndex = rand() % 15;
        } while (used[randomIndex]);

        used[randomIndex] = true;

        int qNum = startQ + randomIndex;
        int lineStart = qNum * linesPerQuestion;

        string q = allLines[lineStart];
        string op1 = allLines[lineStart + 1];
        string op2 = allLines[lineStart + 2];
        string op3 = allLines[lineStart + 3];
        string op4 = allLines[lineStart + 4];

        int ans = stoi(allLines[lineStart + 5]);

        int user_choice = 0;
        int time_left = 10;

        system("cls");
        cout << "====================\n";
        cout << "     QUIZ TIME!    \n";
        cout << "====================\n\n";
        cout << "Question " << i << ": " << q << endl;
        cout << op1 << endl;
        cout << op2 << endl;
        cout << op3 << endl;
        cout << op4 << endl;

        cout << "\nAvailable Lifelines: ";
        if (!lifeline5050)
        {
            cout << "50/50(5)  ";
        }
        if (!lifelineSkip)
        {
            cout << "Skip(6)  ";
        }
        if (!lifelineReplace)
        {
            cout << "Replace(7)  ";
        }
        if (!lifelineExtraTime)
        {
            cout << "ExtraTime(8)";
        }
        cout << endl;
        cout << "\nEnter your option (1-4) or Lifeline number: ";

        while (time_left > 0)
        {
            if (_kbhit())
            {
                char ch = _getch();
                if (ch >= '1' && ch <= '4')
                {
                    user_choice = ch - '0';
                    break;
                }
                else if (ch == '5' && !lifeline5050)
                {
                    lifeline5050 = true;
                    cout << "\n50/50 Lifeline used! Two wrong options removed.\n";
                    int removed = 0;
                    if (ans != 1 && removed < 2)
                    {
                        op1 = "";
                        removed++;
                    }
                    if (ans != 2 && removed < 2)
                    {
                        op2 = "";
                        removed++;
                    }
                    if (ans != 3 && removed < 2)
                    {
                        op3 = "";
                        removed++;
                    }
                    if (ans != 4 && removed < 2)
                    {
                        op4 = "";
                        removed++;
                    }
                    cout << op1 << endl << op2 << endl << op3 << endl << op4 << endl;
                    cout << "\nEnter your option (1-4): ";
                }
                else if (ch == '6' && !lifelineSkip)
                {
                    lifelineSkip = true;
                    user_choice = -1;
                    break;
                }
                else if (ch == '7' && !lifelineReplace)
                {
                    lifelineReplace = true;
                    do
                    {
                        randomIndex = rand() % 15;
                    } while (used[randomIndex]);

                    used[randomIndex] = true;
                    qNum = startQ + randomIndex;
                    lineStart = qNum * linesPerQuestion;
                    q = allLines[lineStart];
                    op1 = allLines[lineStart + 1];
                    op2 = allLines[lineStart + 2];
                    op3 = allLines[lineStart + 3];
                    op4 = allLines[lineStart + 4];
                    ans = stoi(allLines[lineStart + 5]);
                    cout << "\nQuestion Replaced!\n";
                    cout << q << endl << op1 << endl << op2 << endl << op3 << endl << op4 << endl;
                    cout << "\nEnter your option (1-4): ";
                }
                else if (ch == '8' && !lifelineExtraTime)
                {
                    lifelineExtraTime = true;
                    time_left += 10;
                    cout << "\nExtra Time Lifeline used! 10 seconds added.\n";
                    cout << "\nEnter your option (1-4): ";
                }
            }
            cout << "\rEnter your option (1-4) | Time left: " << time_left << "s : ";
            Sleep(1000);
            time_left--;
        }

        if (user_choice == 0)
        {
            totalScore += calculateScore(0, 1, dlevel, streak);
            wrongCount++;
        }
        else if (user_choice == ans)
        {
            totalScore += calculateScore(1, 0, dlevel, streak);
            correctCount++;
        }
        else
        {
            totalScore += calculateScore(0, 0, dlevel, streak);
            wrongCount++;

            wrongQs[wrongCountIndex] = q;
            wrongOp1[wrongCountIndex] = op1;
            wrongOp2[wrongCountIndex] = op2;
            wrongOp3[wrongCountIndex] = op3;
            wrongOp4[wrongCountIndex] = op4;
            wrongAns[wrongCountIndex] = ans;
            wrongCountIndex++;
        }

        system("cls");

        if (user_choice == 0)
        {
            cout << "\nTime's up! No Answer Selected. (-2 Points)\n";
        }
        else if (user_choice == -1)
        {
            cout << "\nQuestion Skipped! No Penalty.\n";
        }
        else
        {
            cout << "\nYou selected: " << user_choice << endl << endl;
            if (user_choice == ans)
            {
                cout << "====================\n";
                cout << "      CORRECT!      \n";
                cout << "====================\n\n";
                cout << "You Earned 10 Points!\n";
            }
            else
            {
                cout << "====================\n";
                cout << "       WRONG!       \n";
                cout << "====================\n\n";
                cout << "Correct Answer: \n";
                if (ans == 1)
                {
                    cout << op1 << endl;
                }
                else if (ans == 2)
                {
                    cout << op2 << endl;
                }
                else if (ans == 3)
                {
                    cout << op3 << endl;
                }
                else
                {
                    cout << op4 << endl;
                }
            }
        }

        cout << "\nPress ENTER to continue...";
        cin.ignore();
        cin.get();
    }

    system("cls");
    cout << "==========================\n";
    cout << "        QUIZ ENDED        \n";
    cout << "==========================\n\n";

    cout << "Your Final Score: " << totalScore << endl << endl;
    string name;
    cout << "Enter your name: ";
    getline(cin, name);

    saveHighScore(totalScore, name);
    saveQuizLog(name, correctCount, wrongCount, totalScore);

    char reviewChoice;
    cout << "\nDo you want to review incorrect questions? (Y/N): ";
    cin >> reviewChoice;
    if (reviewChoice == 'Y' || reviewChoice == 'y')
    {
        system("cls");
        cout << "====================================\n";
        cout << "     REVIEW INCORRECT QUESTIONS        \n";
        cout << "====================================\n\n";
        for (int i = 0; i < wrongCountIndex; i++)
        {
            cout << "Question: " << wrongQs[i] << endl;
            cout << wrongOp1[i] << endl;
            cout << wrongOp2[i] << endl;
            cout << wrongOp3[i] << endl;
            cout << wrongOp4[i] << endl;
            cout << "Correct Answer: ";
            if (wrongAns[i] == 1)
            {
                cout << wrongOp1[i] << endl;
            }
            else if (wrongAns[i] == 2)
            {
                cout << wrongOp2[i] << endl;
            }
            else if (wrongAns[i] == 3)
            {
                cout << wrongOp3[i] << endl;
            }
            else
            {
                cout << wrongOp4[i] << endl;
            }
            cout << "=========================================" << endl;
        }
        cout << "\nPress ENTER to continue...";
        cin.ignore();
        cin.get();
        system("cls");
    }

    char replayChoice;
    cout << "\nDo you want to replay the quiz with new questions? (Y/N): ";
    cin >> replayChoice;
    if (replayChoice == 'Y' || replayChoice == 'y')
    {
        system("cls");
        file(fname, dlevel);
    }

    cout << "\nPress ENTER to return to MENU...";
    cin.ignore();
    cin.get();
    system("cls");
}

int calculateScore(int isCorrect, int isUnanswered, int dlevel, int& streak)
{
    int score = 0;

    if (isUnanswered == 1)
    {
        streak = 0;
        return -2;
    }

    if (isCorrect == 1)
    {
        score += 10;
        streak++;
        if (streak == 3)
        {
            score += 5;
        }
        if (streak == 5)
        {
            score += 15;
        }
    }
    else
    {
        streak = 0;
        if (dlevel == 1)
        {
            score -= 2;
        }
        else if (dlevel == 2)
        {
            score -= 3;
        }
        else
        {
            score -= 5;
        }
    }

    return score;
}

void saveHighScore(int score, string& name)
{
    time_t now = time(0);
    tm ltm;
    localtime_s(&ltm, &now);
    char dateStr[20];
    strftime(dateStr, sizeof(dateStr), "%d-%m-%Y", &ltm);

    ofstream fout("high_scores.txt", ios::app);
    fout << name << " " << score << " " << dateStr << endl;
    fout.close();
}

void displayHighScores()
{
    ifstream fin("high_scores.txt");

    string line;
    string names[100], dates[100];
    int scores[100], count = 0;

    while (getline(fin, line))
    {
        if (line.empty())
        {
            continue;
        }

        size_t lastSpace = line.find_last_of(' ');
        string date = line.substr(lastSpace + 1);

        size_t secondLastSpace = line.find_last_of(' ', lastSpace - 1);
        string scoreStr = line.substr(secondLastSpace + 1, lastSpace - secondLastSpace - 1);

        string name = line.substr(0, secondLastSpace);

        names[count] = name;
        scores[count] = stoi(scoreStr);
        dates[count] = date;
        count++;
    }
    fin.close();

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (scores[j] > scores[i])
            {
                swap(scores[i], scores[j]);
                swap(names[i], names[j]);
                swap(dates[i], dates[j]);
            }
        }
    }

    cout << "===========================\n";
    cout << "     TOP 5 HIGH SCORES        \n";
    cout << "===========================\n\n";
    int top = min(count, 5);
    for (int i = 0; i < top; i++)
    {
        cout << i + 1 << ". " << names[i] << " - " << scores[i] << " points" << " - " << dates[i] << endl;
    }
    cout << "\nPress ENTER to return to MENU...";
    cin.ignore();
    cin.get();
    system("cls");
}

void saveQuizLog(string playerName, int correctCount, int wrongCount, int totalScore)
{
    time_t now = time(0);
    tm ltm;
    localtime_s(&ltm, &now);
    char dateTimeStr[30];
    strftime(dateTimeStr, sizeof(dateTimeStr), "%d-%m-%Y %H:%M:%S", &ltm);

    ofstream fout("quiz_logs.txt", ios::app);
    fout << "Player: " << playerName << endl;
    fout << "Date & Time: " << dateTimeStr << endl;
    fout << "Correct Answers: " << correctCount << endl;
    fout << "Wrong Answers: " << wrongCount << endl;
    fout << "Total Score: " << totalScore << endl;
    fout << "=============================" << endl;
    fout.close();
}