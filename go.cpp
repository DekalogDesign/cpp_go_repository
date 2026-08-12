#include <iostream>
//=========================
//main entry point
//=========================



//Functions 

    //Print Empty Board

    void printBoard(char board[9][9])
    {
    std::cout << "   ";
    for (int col = 1; col <= 9; col++)
    {
        std::cout << "   " << col;
    }
    std::cout << std::endl;

    for (int row = 0; row < 9; row++)
    {
        std::cout << row + 1 << "   ";
        for (int col = 0; col < 9; col++)
        {
            std::cout << board[row][col] << "   ";
        }
        std::cout << std::endl;
    }
    }

    //check for liberties
    int countLiberties(char board[9][9], int boardX, int boardY)
    {


        int liberties = 0;
        
        //Above
        if (boardY - 1 >= 0 && board[boardY - 1][boardX] == '.')
        {
            liberties++;
        }
        //Below
        if (boardY + 1 < 9 && board[boardY + 1][boardX] == '.')
        {
            liberties++;
        }
        //Left
        if (boardX - 1 >= 0 && board[boardY][boardX - 1] == '.')
        {
            liberties++;
        }
        //Right
        if (boardX + 1 < 9 && board[boardY][boardX + 1] == '.')
        {
            liberties++;
        }
        return liberties;
    }
    
    //check for connected stones
    int countConnectedStones(char board[9][9], int boardX, int boardY, char currentPlayer)
    {
        int connectedStones = 0;

        //Above
        if (boardY - 1 >= 0 && board[boardY - 1][boardX] == currentPlayer)
        {
            connectedStones++;
        }
        //Below
        if (boardY + 1 < 9 && board[boardY + 1][boardX] == currentPlayer)
        {
            connectedStones++;
        }
        //Left
        if (boardX - 1 >= 0 && board[boardY][boardX - 1] == currentPlayer)
        {
            connectedStones++;
        }
        //Right
        if (boardX + 1 < 9 && board[boardY][boardX + 1] == currentPlayer)
        {
            connectedStones++;
        }
        return connectedStones;
    }

    //Is on the board
    bool isOnBoard(int x, int y)
    {
        return (x >= 0 && x < 9 && y >= 0 && y < 9);
    }
struct Position
{
    int x;
    int y;
};
//libertiesinGroup Counter Algorithm

    int countLibertiesInGroup(char board[9][9], int startX, int startY, char colour)
    {
        bool visited[9][9];
        bool libertyVisited[9][9];

        for (int row = 0; row < 9; row++)
        {
            for (int col = 0; col < 9; col++)
            {
                visited[row][col] = false;
                libertyVisited[row][col] = false;
            }
        }

        Position toCheck[81];
        int toCheckCount = 0;
        int currentStone = 0;
        int libertiesinGroup = 0;

        toCheck[toCheckCount] = {startX, startY};
        toCheckCount++;    

        while (currentStone < toCheckCount)
        {
            Position Stone = toCheck[currentStone];
            currentStone++;

            int x = Stone.x;
            int y = Stone.y;
            
            if (visited[y][x])
            {
                continue;
            }
            visited[y][x] = true;

        //Above Liberty
            if (y - 1 >= 0 && board[y - 1][x] == '.' && !libertyVisited[y - 1][x])
            {
                libertiesinGroup++;
                libertyVisited[y - 1][x] = true;
                
            }

        //Below LIberty
            if (y + 1 < 9 && board[y + 1][x] == '.' && !libertyVisited[y + 1][x])
            {
                libertiesinGroup++;
                libertyVisited[y + 1][x] = true;
            }

        //Left Liberty
            if (x - 1 >= 0 && board[y][x - 1] == '.' && !libertyVisited[y][x - 1])
            {
                libertiesinGroup++;
                libertyVisited[y][x - 1] = true;
            }

        //Right Liberty
            if (x + 1 < 9 && board[y][x + 1] == '.' && !libertyVisited[y][x + 1])
            {
                libertiesinGroup++;
                libertyVisited[y][x + 1] = true;
            }
            
        //Above Same Colour Stone
            if (y - 1 >= 0 && board[y - 1][x] == colour && !visited[y - 1][x])
            {
                toCheck[toCheckCount] = {x, y - 1};
                toCheckCount++;
            }

        //Below Same Colour Stone
            if (y + 1 < 9 && board[y + 1][x] == colour && !visited[y + 1][x])
            {
                toCheck[toCheckCount] = {x, y + 1};
                toCheckCount++;
            }

        //Left Same Colour Stone
            if (x - 1 >= 0 && board[y][x - 1] == colour && !visited[y][x - 1])
            {
                toCheck[toCheckCount] = {x - 1, y};
                toCheckCount++;
            }

        //Right
            if (x + 1 < 9 && board[y][x + 1] == colour && !visited[y][x + 1])
            {
                toCheck[toCheckCount] = {x + 1, y};
                toCheckCount++;
            }

        }
        return libertiesinGroup;
    }



//GroupSize Counter Algorithm
    int countGroupSize(char board[9][9], int startX, int startY, char colour)   
    {
        bool visited[9][9];

        for (int row = 0; row < 9; row++)
        {
            for (int col = 0; col < 9; col++)
            {
                visited[row][col] = false;
            }
        }
    

        Position toCheck[81];
        int toCheckCount = 0;
        int currentStone = 0;
        int groupSize = 0;

        toCheck[toCheckCount] = {startX, startY};
        toCheckCount++;
    
        while (currentStone < toCheckCount)
        {
            Position Stone =toCheck [currentStone];
            currentStone++;

            int x = Stone.x;
            int y = Stone.y;

            if (visited[y][x])
            {
                continue;
            }
            visited[y][x] = true;
            groupSize++;

            //Above
            if (y - 1 >= 0 && board[y - 1][x] == colour && !visited[y - 1][x])
            {
                toCheck[toCheckCount] = {x, y - 1};
                toCheckCount++;
            }

            //Below
            if (y + 1 < 9 && board[y + 1][x] == colour && !visited[y + 1][x])
            {
                toCheck[toCheckCount] = {x, y + 1};
                toCheckCount++;
            }

            //Left
            if (x - 1 >= 0 && board[y][x - 1] == colour && !visited[y][x - 1])
            {
                toCheck[toCheckCount] = {x - 1, y};
                toCheckCount++;
            }

            //Right
            if (x + 1 < 9 && board[y][x + 1] == colour && !visited[y][x + 1])
            {
                toCheck[toCheckCount] = {x + 1, y};
                toCheckCount++;
            }

        }

        return groupSize;
    }

//removeGroup

void removeGroup(char board[9][9], int startX, int startY, char colour)
    {
    bool visited[9][9];
    for (int row = 0; row < 9; row++)
        {
            for (int col = 0; col < 9; col++)
            {
                visited[row][col] = false;
            }
        }
         Position toCheck[81];
        int toCheckCount = 0;
        int currentStone = 0;
        

        toCheck[toCheckCount] = {startX, startY};
        toCheckCount++;

    
        while (currentStone < toCheckCount)
        {
            Position Stone =toCheck [currentStone];
            currentStone++;

            int x = Stone.x;
            int y = Stone.y;

            if (visited[y][x])
            {
                continue;
            }
            visited[y][x] = true;
            board[y][x] = '.';
            

            //Above
            if (y - 1 >= 0 && board[y - 1][x] == colour && !visited[y - 1][x])
            {
                toCheck[toCheckCount] = {x, y - 1};
                toCheckCount++;
            }

            //Below
            if (y + 1 < 9 && board[y + 1][x] == colour && !visited[y + 1][x])
            {
                toCheck[toCheckCount] = {x, y + 1};
                toCheckCount++;
            }

            //Left
            if (x - 1 >= 0 && board[y][x - 1] == colour && !visited[y][x - 1])
            {
                toCheck[toCheckCount] = {x - 1, y};
                toCheckCount++;
            }

            //Right
            if (x + 1 < 9 && board[y][x + 1] == colour && !visited[y][x + 1])
            {
                toCheck[toCheckCount] = {x + 1, y};
                toCheckCount++;
            }

        }

    
    }
    
int main ()
{

//======================
//board initialisation
//======================

char board [9][9];
// fill board
for (int row=0; row < 9; row ++)  
{
    for (int col= 0; col < 9; col++)
    {
    board[row][col] = '.';
    }
}
printBoard(board);

//======================
// Player State
//======================

char currentPlayer = 'B';


//======================
// Main Game Loop
//======================

while (true)
{

    int x, y;

    std::cout << "Player " << currentPlayer << " turn." << std::endl;
    std::cout << "Enter x y (1-9): ";
    std::cin >> x >> y;

// check coordinates are valid - Input Validation
    if (x < 1 || x > 9 || y < 1 || y > 9)
    {
        std::cout << " Coordinates out of bounds. Please use numbers between 1 and 9." 
        << std::endl; continue;

    }
// check intersection is empty - Move Validation
    if (board[y-1][x-1] != '.')
    {
        std::cout << "Position already occupied. Try again." << std::endl;
        continue;
    }
    board [y-1][x-1] = currentPlayer;
        int boardX = x -1;
        int boardY = y -1;


  //Capture Detection =============================
         //Opponent Detector

    char opponent;
        
        if (currentPlayer == 'W') 
        {
            opponent = 'B';
        }
        else
        {
            opponent = 'W';
        }

    if (boardY - 1 >= 0 && board[boardY - 1][boardX] == opponent)
        {
            int opponentLiberties = countLibertiesInGroup (board, boardX, boardY - 1, opponent);
            
                std::cout << "Opponent Group Liberties Above: " << opponentLiberties << std::endl;
                          
            if (opponentLiberties == 0)
            {
                std::cout << "Capture Detected Above" << std::endl;

                removeGroup(board, boardX, boardY - 1, opponent);
            }
        }
    if (boardY + 1 < 9 && board[boardY + 1][boardX] == opponent)
        {
            int opponentLiberties = countLibertiesInGroup (board, boardX, boardY + 1, opponent);
            
            std::cout << "Opponent Group Liberties Below: " << opponentLiberties << std::endl;

            if (opponentLiberties == 0)
            {
                std::cout << "Caputure Detected Below" << std::endl;

                removeGroup(board, boardX, boardY + 1, opponent);

            }
        }
    
    if (boardX - 1 >= 0 && board[boardY][boardX - 1] == opponent)
        {
            int opponentLiberties = countLibertiesInGroup (board, boardX - 1, boardY, opponent);

            std::cout << "Opponent Group Liberties Left: " << opponentLiberties << std::endl;

            if (opponentLiberties == 0)
            {
                std::cout << "Capture Detected Left" << std::endl;

                removeGroup(board, boardX - 1, boardY, opponent);
            }

    if (boardX + 1 < 9 && board[boardY][boardX +  1] == opponent)
        {
            int opponentLiberties = countLibertiesInGroup (board, boardX + 1, boardY, opponent);

            std::cout << "Opponent Group Liberties Right: " << opponentLiberties << std::endl;

            if (opponentLiberties == 0)
            {
                std::cout << "Capture Detected Right" << std::endl;
            
                removeGroup(board, boardX + 1, boardY, opponent);
            }
        }
        }

    
    
    
        int currentPlayerLiberties = countLibertiesInGroup(board, boardX, boardY, currentPlayer);
            
        if (currentPlayerLiberties == 0)
        {
            board[boardY][boardX] = '.';
            std::cout << "Illegal Move Detected - Try Again" << std::endl;
            continue;
        }




        //debug code continues here
 
int groupSize = countGroupSize(board, boardX, boardY, currentPlayer);
    std::cout << "Group size " << groupSize << std::endl;
    
int connectedStones = countConnectedStones(board, boardX, boardY, currentPlayer);
    std::cout << "Connected Stones Found: " << connectedStones << std::endl;

int liberties = countLiberties(board, boardX, boardY);
    std::cout << "Liberties Found: " << liberties << std::endl;

int libertiesinGroup = countLibertiesInGroup(board, boardX, boardY, currentPlayer);
    std::cout << "Group Liberties: " << libertiesinGroup << std::endl;


printBoard(board);


    //switch active player
          if (currentPlayer == 'B')
    {
        currentPlayer = 'W';
    }
    else
    {
        currentPlayer = 'B';
    }
    
}//end of loop
return 0;
}//end of main

