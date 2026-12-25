#include<iostream>
#include<ctime>
#include<cstdlib>
#include<conio.h>
#include<stdexcept>
#include<limits>
#include<string>

using namespace std;

void greet()
{
    cout<<"------------------------------------------\n";
    cout<<"    Welcome to Color Guessing Master\n";
    cout<<"------------------------------------------\n";
}

int startGame(string playerName)
{
    string colors[15]={"red","blue","green","yellow","orange","purple","pink","brown","black","white","gray","cyan","magenta","lime","maroon"};
    
    int choice;
    bool validChoice=false;

    while(!validChoice)
    {
        cout<<"\nSelect Difficulty Level:\n";
        cout<<"1. Easy (5 colors)\n";
        cout<<"2. Medium (10 colors)\n";
        cout<<"3. Hard (15 colors)\n";
        cout<<"Enter choice: ";
        
        try
        {
            if(!(cin>>choice))
            {
                throw runtime_error("Invalid input type! Please enter a number.");
            }
            if(choice<1||choice>3)
            {
                throw invalid_argument("Choice must be 1, 2, or 3.");
            }
            validChoice=true;
        }
        catch(const exception& e)
        {
            cout<<"Exception Caught: "<<e.what()<<endl;
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(),'\n'); 
        }
    }

    int colorCount;
    if(choice==1){colorCount=5;}
    else if(choice==2){colorCount=10;}
    else{colorCount=15;}
    
    cout<<"\nAvailable Colors:\n";
    for(int i=0;i<colorCount;i++)cout<<colors[i]<<"  ";
    cout<<"\n\n";

    srand(time(0));
    int score=0,wrong=0;

    cout<<"You have 25 seconds for each guess.\n";
    cout<<"5 wrong attempts allowed.\n\n";

    while(true)
    {
        if(wrong==5)break;

        string correctColor=colors[rand()%colorCount];
        cout<<"Guess the color: ";

        string guess="";
        time_t startTime=time(0);

        while(true)
        {
            if(difftime(time(0),startTime)>=25)
            {
                cout<<"\nTime exceeded! Game Over.\n";
                return score;
            }

            if(kbhit())
            {
                char ch=getch();
                if(ch==13) 
                {
                    cout<<endl;
                    break;
                }
                if(ch==8)
                {
                    if(!guess.empty())
                    {
                        guess.pop_back();
                        cout<<"\b \b";
                    }
                }
                else
                {
                    guess+=ch;
                    cout<<ch;
                }
            }
        }

        bool valid=false;
        for(int i=0;i<colorCount;i++)
        {
            if(guess==colors[i])valid=true;
        }

        if(!valid)
        {
            wrong++;
            cout<<"Invalid color! Attempts left: "<<5-wrong<<endl;
            continue;
        }

        if(guess==correctColor)
        {
            score++;
            cout<<"Correct! Score: "<<score<<endl;
        }
        else
        {
            wrong++;
            cout<<"Wrong! Attempts left: "<<5-wrong<<endl;
        }
    }

    return score;
}

int main()
{
    greet();

    string playerName;
    cout<<"Enter player name: ";
    cin>>playerName;

    int highScore=0;
    int menuChoice;

    do
    {
        cout<<"\n===== MAIN MENU =====\n";
        cout<<"1. Start Game\n";
        cout<<"2. High Score\n";
        cout<<"3. Quit\n";
        cout<<"Enter choice: ";
        
        try
        {
            if(!(cin>>menuChoice))
            {
                throw runtime_error("Invalid input type! Please enter a number.");
            }
            
            if(menuChoice==1)
            {
                int score=startGame(playerName);
                cout<<"\nGame Over!\nScore: "<<score<<endl;

                if(score>highScore)
                {
                    highScore=score;
                    cout<<" New High Score!\n";
                }
            }
            else if(menuChoice==2)
            {
                cout<<"\n High Score: "<<highScore<<endl;
            }
            else if(menuChoice==3)
            {
                cout<<"\nThanks for playing, "<<playerName<<"!\n";
            }
            else
            {
                throw invalid_argument("Invalid choice! Select a valid menu option.");
            }
        }
        catch(const exception& e)
        {
            cout<<"Exception Caught: "<<e.what()<<endl;
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(),'\n'); 
        }

    } while(menuChoice!=3);

    return 0;
}
