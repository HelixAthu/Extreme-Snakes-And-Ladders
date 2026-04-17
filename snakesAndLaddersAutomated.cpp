#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>

using namespace std;

struct cell
{
	int index;
	int ladderCordinates[2];
	int snakeCordinates[2];
	bool snakeDead;
};

enum directions
{
	rightDir,
	downDir,
	leftDir,
	upDir
};

class players
{
	public:
		int bulletNum;
		int positionNum;
		int direcNum;
		directions direction;
	players (int bulletNum, int positionNum, directions direction, int direcNum)
	{
		this->bulletNum = bulletNum;
		this->positionNum = positionNum;
		this->direction = direction;
		this->direcNum = direcNum;
	}
	
	int getPosition ()
	{
		return positionNum;
	}
};

int main() {
	int diceNum;
	//int playerNum1 = 0;
	//int playerNum2 = 0;
	//int player1Direction = 1;
	//int player2Direction = 1;
	//directions player1XYDir = rightDir;
	//directions player2XYDir = rightDir;
	cell board[100];
	
	bool player1HasKilledSnake = false;
	bool player2HasKilledSnake = false;
	
	
	// make 2 player as objects
	players player1 (0, 0, rightDir, 1);
	players player2 (0, 0, rightDir, 1);
	
	
	// Setup the player attributes
	int playerNum1 = player1.bulletNum;
	int playerNum2 = player2.bulletNum;
	int player1Direction = player1.direcNum;
	int player2Direction = player2.direcNum;
	directions player1XYDir = player1.direction;
	directions player2XYDir = player2.direction;


	// Set up the seed
	srand(time(0));
	
	
	// Get user input for snakes and ladders
	int snakeNum;
	int ladderNum;
	
	// Track the players bullets -- UPDATED
	//int player1Bullets = 0;
	//int player2Bullets = 0;
	int player1Bullets = player1.bulletNum;
	int player2Bullets = player2.bulletNum;
	
	
	// Track the turns the dice is turned
	int turn1 = 0;
	int turn2 = 0;
	
	// Track the killed snakes cell
	int killedSnake1Temp;
	int killedSnake2Temp;
	
	
	/*
	cout << "\nEnter the number of ladders to be added[Only 0-10]: ";
	cin >> ladderNum;
	cout << "\nEnter the number of snakes to be added[Only 0-10]: ";
	cin >> snakeNum;
	cout << "\n";
	*/
	/*
	int ladderPointsArray[ladderNum];
	int ladderCordinatesArraySize = sizeof(ladderPointsArray)/ sizeof(int);
	int snakesPointsArray[snakeNum];
	int snakesCordinatesArraySize = sizeof(snakesPointsArray)/ sizeof(int);
	*/
	
	
	// Make a file to write the commands to
	//ofstream test("ofStreamText.txt", ios::app);
	
	
	// Make stream to read the file to get cordinates
	ifstream streamName("snakesAndLaddersCordinates.txt");
	string cordinates;
	int intCordinates;	// Make the read string cordinates an int
	
	getline(streamName, cordinates);
	intCordinates = stoi(cordinates);	// Store this temporary
	ladderNum = intCordinates;
	
	getline(streamName, cordinates);
	intCordinates = stoi(cordinates);
	snakeNum = intCordinates;
	
	int ladderPointsArray[ladderNum];
	int ladderCordinatesArraySize = sizeof(ladderPointsArray)/ sizeof(int);
	int snakesPointsArray[snakeNum];
	int snakesCordinatesArraySize = sizeof(snakesPointsArray)/ sizeof(int);
	
	// Get the ladder cordinates from the file
	for (int i = 0; i < ladderNum; i++) {
		getline(streamName, cordinates);
		int start = stoi(cordinates);

		getline(streamName, cordinates);
		int end = stoi(cordinates);

		// Add ladder to board
		board[start].ladderCordinates[0] = start;
		board[start].ladderCordinates[1] = end;
		ladderPointsArray[i] = start;
	}

	// Get the snake cordinates from the file
	for (int i = 0; i < snakeNum; i++) {
		getline(streamName, cordinates);
		int start = stoi(cordinates);

		getline(streamName, cordinates);
		int end = stoi(cordinates);

		// Add snake to board
		board[start].snakeCordinates[0] = start;
		board[start].snakeCordinates[1] = end;
		snakesPointsArray[i] = start;
	}
	
	
	// Random snakes and ladder generation	-- OUTDATED
	/*
	int iterations = 0;
	int ladderArrayIndex = 0;
	int snakeArrayIndex = 0;
	bool allSnakesNotMade = true;
	bool allLaddersNotMade = true;
	
	while (allSnakesNotMade || allLaddersNotMade)
	{
		int ladderTemp1 = (rand() % 99) + 1;
		int ladderTemp2 = (rand() % 99) + 1;
		int snakeTemp1 = (rand() % 99) + 1;
		int snakeTemp2 = (rand() % 99) + 1;
		
		if (ladderArrayIndex < ladderNum && ladderTemp1 < ladderTemp2)
		{
			ladderPointsArray[ladderArrayIndex] = ladderTemp1;
			board[ladderTemp1].ladderCordinates[0] = ladderTemp1;
			board[ladderTemp1].ladderCordinates[1] = ladderTemp2;
			ladderArrayIndex++;
		}
		
		if (snakeArrayIndex < snakeNum && snakeTemp1 > snakeTemp2)
		{
			snakesPointsArray[snakeArrayIndex] = snakeTemp1;
			board[snakeTemp1].snakeCordinates[0] = snakeTemp1;
			board[snakeTemp1].snakeCordinates[1] = snakeTemp2;
			snakeArrayIndex++;
		}
		
		if (ladderArrayIndex >= ladderNum)
		{
			allLaddersNotMade = false;
		}
		if (snakeArrayIndex >= snakeNum)
		{
			allSnakesNotMade = false;
		}
	}
	*/
	cout << "\nSnakes and ladders are made\n";
	

	// Initialize the board
	for (int i = 0; i < 100; i++)
	{
		board[i].index = i + 1;
	}
	

	// Banner
	cout << R"(
⠀⠀⠀⠀⠀⠀⠀⠀. ⠀⠀⠀⠀⣀⣀⣄⣄⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀.:.⢠⡖⣻⠉⢿⣿⠆⠈⠙⢶⣤⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀ ⠀⠘⣷⡚⠒⠊⠙⠂⠀⠀⢆⣱⡘⡷⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⡟⠛⠳⣖⠒⠒⢙⡤⣿⣷⠃⢳⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇⠀⠀⢻⠆⠤⠤⡗⣿⢻⣼⢀⢷⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⠇⠀⠸⣼⣏⡒⢲⠟⡟⣾⡾⣎⢾⡆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡾⠀⢸⡴⢻⠃⠀⡜⢸⣻⠴⠛⠁⢸⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⡇⣰⣰⣷⠏⠀⢰⠃⣿⣷⢳⣰⣤⡏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⠹⣯⣿⣟⠢⢤⣇⣸⣿⡽⣧⣿⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠹⣶⣭⠓⠌⠉⡛⠉⣿⣼⣾⠟⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣼⠃⠀⠀⣰⠁⣼⣿⠟⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣸⠃⠀⠀⠐⠁⣴⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⠇⠀⠀⠀⠀⣼⠏⢰⢦⡀⠀⠀⠀⠀⠀⣀⡠⠤⠤⠤⠤⣀⡀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡿⠀⡀⠀⠀⣸⡟⠀⠈⢯⡓⠦⢤⡤⠴⠚⠁⠀⠀⠀⠀⠀⢘⠍⠳⡄⠀⠀⠀⠀
⠀⠀⢀⣠⠤⠖⠒⡒⠒⠢⢤⡗⢤⡉⢺⠒⣿⡃⣀⣀⣠⠽⠷⠒⠛⠉⠉⣉⣉⣛⣛⣛⣛⡉⠀⠀⣸⠀⠀⠀⠀
⢀⡴⠋⠀⠀⢠⠊⠀⠀⠀⢸⡇⢄⡈⠛⣏⣿⠉⠁⠀⢀⣠⠤⠖⠚⠉⠉⠀⠀⠀⠓⠦⣄⠉⠙⠚⠯⣄⡀⠀⠀
⡜⠀⠀⠀⠀⢸⣤⡶⠦⢤⣼⣇⠀⠈⢉⣧⢿⣧⠴⠚⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⣷⠀⠀⠀⠀⠉⢦⠀
⣇⠀⠀⠀⠀⠈⠳⣄⣀⣀⣈⣿⠑⠢⠤⠼⡞⣿⡄⠀⠀⠀⠀⠀⢀⣀⣠⡤⠴⠶⠶⠒⠒⢿⡇⠀⠀⠀⠀⠸⡆
⠘⣦⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢇⠈⠐⠂⠙⣖⠻⣤⣠⣤⡶⠞⠋⠉⠀⠀⠀⠀⠀⠀⢀⡼⠃⠀⠀⠀⠀⢸⠇
⠀⠈⠓⢦⣀⠀⠀⠀⠀⠀⠀⠀⠘⢧⡀⠀⠀⠈⠢⠀⠉⠓⠦⠤⢤⣀⣠⠤⠤⠤⠒⠚⠉⠀⠀⠀⠀⠀⣠⡟⠁
⠀⠀⠀⠀⠈⠙⠓⠲⠶⠶⠶⠶⠞⠛⠓⢄⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣴⠟⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠒⠤⢄⣀⡀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣀⣀⣤⠴⠞⠋⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀
	)" << endl;

	
	// Game loop with 2 automated players
	while (true)
	{
		int dice1 = (rand() % 6) + 1;
		int dice2 = (rand() % 6) + 1;
		
		// Give player1 a max of 3 bullets when played 6
		if (dice1 == 6 && player1Bullets < 3)
		{
			player1Bullets++;
			cout << "\nPlayer 1 rolled a 6 and now has " << player1Bullets << " bullets\n";
		}
		
		// Give player2 a max of 3 bullets when played 6
		if (dice2 == 6 && player2Bullets < 3)
		{
			player2Bullets++;
			cout << "\nPlayer 2 rolled a 6 and now has " << player2Bullets << " bullets\n";
		}
		
		// Give players another chance when they roll a 3	--OUTDATED	
		/*
		while (dice1 == 3)
		{
			player1Direction *= -1;
			dice1 = (rand() % 6) + 1;
			cout << "\nPlayer 1 rolled a 3 and is going in " << player1Direction << " direction\n" ;
		}
		
		while (dice2 == 3)
		{
			player2Direction *= -1;
			dice2 = (rand() % 6) + 1;
			cout << "\nPlayer 2 rolled a 3 and is going in " << player2Direction << " direction\n" ;
		}
		*/
		
		// Player 1 replays when a 3 is hit
		while (dice1 == 3)
		{
			dice1 = (rand() % 6) + 1;
			
			if (player1XYDir == rightDir)
			{
				player1XYDir = downDir;
			}
			else if (player1XYDir == downDir)
			{
				player1XYDir = leftDir;
			}
			else if (player1XYDir == leftDir)
			{
				player1XYDir = upDir;
			}
			else if (player1XYDir == upDir)
			{
				player1XYDir = rightDir;
			}
			
			cout << "\nPlayer 1 rolled a 3 and is going in " << player1XYDir << " direction\n" ;
			//test << "\nPlayer 1 rolled a 3 and is going in " << player1XYDir << " direction\n" ;
		}
		
		
		// Player 2 replays when a 3 is hit
		while (dice2 == 3)
		{
			dice2 = (rand() % 6) + 1;
			
			if (player2XYDir == rightDir)
			{
				player2XYDir = downDir;
			}
			else if (player2XYDir == downDir)
			{
				player2XYDir = leftDir;
			}
			else if (player2XYDir == leftDir)
			{
				player2XYDir = upDir;
			}
			else if (player2XYDir == upDir)
			{
				player2XYDir = rightDir;
			}
			
			cout << "\nPlayer 2 rolled a 3 and is going in " << player2XYDir << " direction\n" ;
			//test << "\nPlayer 2 rolled a 3 and is going in " << player2XYDir << " direction\n" ;
		}
		
		
		// Move player 1		
		if (player1XYDir == rightDir)
		{
			playerNum1 += dice1;
		}
		else if (player1XYDir == downDir)
		{
			for (int i = 0; i < dice1; i++)
			{
				playerNum1 -= 11;
				
				if (playerNum1 < 0)
				{
					playerNum1 += 11;
				}
			}
		}
		else if (player1XYDir == leftDir)
		{
			playerNum1 -= dice1;
		}
		else if (player1XYDir == upDir)
		{
			for (int i = 0; i < dice1; i++)
			{
				playerNum1 += 11;
				
				if (playerNum1 > 100)
				{
					playerNum1 -= 11;
				}
			}
		}
		
		// Cut player 2 if player 1 lands on player 2s position
		if (playerNum1 == playerNum2)
		{
			playerNum2 = 1;
			cout << "\nPlayer 1 terminated Player 2\n";
			cout << "Player 1 is now on: " << playerNum1 << "\n";
			cout << "Player 2 is now on: " << playerNum2 << "\n";
		}
		
		
		
		// Move player 2
		if (player2XYDir == rightDir)
		{
			playerNum2 += dice2;
		}
		else if (player2XYDir == downDir)
		{
			for (int i = 0; i < dice2; i++)
			{
				playerNum2 -= 11;
				
				if (playerNum2 < 0)
				{
					playerNum2 += 11;
				}
			}
		}
		else if (player2XYDir == leftDir)
		{
			playerNum2 -= dice2;
		}
		else if (player2XYDir == upDir)
		{
			for (int i = 0; i < dice2; i++)
			{
				playerNum2 += 11;
				
				if (playerNum2 > 100)
				{
					playerNum2 -= 11;
				}
			}
		}
		
		// Cut player 1 if player 2 lands on player 1s position
		if (playerNum2 == playerNum1)
		{
			playerNum1 = 1;
			cout << "\nPlayer 2 terminated Player 1\n";
			cout << "Player 1 is now on: " << playerNum1 << "\n";
			cout << "Player 2 is now on: " << playerNum2 << "\n";
		}
		
		// Move players	--OUTDATED
		//playerNum1 += dice1 * player1Direction;
		//playerNum2 += dice2 * player2Direction;
		
		
		// Keep a 0 limit
		if (playerNum1 <= 0)
		{
			playerNum1 = 0;
		}
		
		if (playerNum2 <= 0)
		{
			playerNum2 = 0;
		}
		
		
		// Ladder logic
		for (int i = 0; i < ladderCordinatesArraySize; i++)
		{
			if (board[ladderPointsArray[i]].ladderCordinates[0] == playerNum1)
			{
				playerNum1 = board[ladderPointsArray[i]].ladderCordinates[1];
				cout << "\nPlayer 1 used a ladder and is on cell " << playerNum1 << "\n";
				//test << "\nPlayer 1 used a ladder and is on cell " << playerNum1 << "\n";
			}

			if (board[ladderPointsArray[i]].ladderCordinates[0] == playerNum2)
			{
				playerNum2 = board[ladderPointsArray[i]].ladderCordinates[1];
				cout << "\nPlayer 2 used a ladder and is on cell " << playerNum2 << "\n";
				//test << "\nPlayer 2 used a ladder and is on cell " << playerNum2 << "\n";
			}
		}


		// Snake logic
		for (int i = 0; i < snakesCordinatesArraySize; i++)
		{
			if (board[snakesPointsArray[i]].snakeCordinates[0] == playerNum1)
			{
				//playerNum1 = board[snakesPointsArray[i]].snakeCordinates[1];
				//cout << "\nPlayer 1 hit a snake and is on cell " << playerNum1 << "\n";
				//test << "\nPlayer 1 hit a snake and is on cell " << playerNum1 << "\n";
				
				if (player1Bullets > 0 && board[snakesPointsArray[i]].snakeDead != true)
				{
					board[snakesPointsArray[i]].snakeDead = true;
					player1Bullets--;
					cout << "\nPlayer 1 killed a snake with a bullet and now has " << player1Bullets << " bullets\n";
					killedSnake1Temp = i;
					turn1 = 0;
					player1HasKilledSnake = true;
				}
				else if (board[snakesPointsArray[i]].snakeDead != true)
				{
					playerNum1 = board[snakesPointsArray[i]].snakeCordinates[1];
					cout << "\nPlayer 1 hit a snake and is on cell " << playerNum1 << "\n";
				}
				
			}
			

			if (board[snakesPointsArray[i]].snakeCordinates[0] == playerNum2)
			{
				//playerNum2 = board[snakesPointsArray[i]].snakeCordinates[1];
				//cout << "\nPlayer 2 hit a snake and is on cell " << playerNum2 << "\n";
				//test << "\nPlayer 2 hit a snake and is on cell " << playerNum2 << "\n";
				
				if (player1Bullets > 0 && board[snakesPointsArray[i]].snakeDead != true)
				{
					board[snakesPointsArray[i]].snakeDead = true;
					player1Bullets--;
					cout << "\nPlayer 1 killed a snake with a bullet and now has " << player1Bullets << " bullets\n";
					killedSnake1Temp = i;
					turn1 = 0;
					player1HasKilledSnake = true;
				}
				else if (board[snakesPointsArray[i]].snakeDead != true)
				{
					playerNum2 = board[snakesPointsArray[i]].snakeCordinates[1];
					cout << "\nPlayer 2 hit a snake and is on cell " << playerNum2 << "\n";
				}
				
			}
		}
		
		// Revive killed snakes by player 1
		if (player1HasKilledSnake && turn1 >= 3)
		{
			board[snakesPointsArray[killedSnake1Temp]].snakeDead = false;
			cout << "\nThe snake player 1 killed has revived\n";
			player1HasKilledSnake = false;
			turn1 = 0;
		}
		else if (player1HasKilledSnake)
		{
			turn1++;
		}

		
		// Revive killed snakes by player 2
		if (player2HasKilledSnake && turn2 >= 3)
		{
			board[snakesPointsArray[killedSnake2Temp]].snakeDead = false;
			cout << "\nThe snake player 2 killed has revived\n";
			player2HasKilledSnake = false;
			turn2 = 0;
		}
		else if (player2HasKilledSnake)
		{
			turn2++;
		}

		
		
		// Game over logic
		if (playerNum1 >= 100)
		{
			playerNum1 = 100;
			cout << "\nplayer 1 rolled: " << dice1 << "\n"; 
			cout << "player 1 is on: " << playerNum1 << "\n";
			cout << "player 1 won\n";
			/*test << "\nplayer 1 rolled: " << dice1 << "\n"; 
			test << "player 1 is on: " << playerNum1 << "\n";
			test << "player 1 won\n";*/
			break;
		}
		else if (playerNum2 >= 100)
		{
			playerNum2 = 100;
			cout << "player 2 rolled: " << dice2 << "\n"; 
			cout << "player 2 is on: " << playerNum2 << "\n";
			cout << "player 2 won\n";
			/*test << "player 2 rolled: " << dice2 << "\n"; 
			test << "player 2 is on: " << playerNum2 << "\n";
			test << "player 2 won\n";*/
			break;
		}

		// Print the two players' moves to the screen on each turn
		cout << "\nplayer 1 rolled: " << dice1 << "\n"; 
		cout << "player 1 is on: " << playerNum1 << "\n";
		cout << "player 2 rolled: " << dice2 << "\n"; 
		cout << "player 2 is on: " << playerNum2 << "\n";
		
		/*
		test << "\nplayer 1 rolled: " << dice1 << "\n"; 
		test << "player 1 is on: " << playerNum1 << "\n";
		test << "player 2 rolled: " << dice2 << "\n"; 
		test << "player 2 is on: " << playerNum2 << "\n";
		*/
		
		
	}

	// Close the stream
	//test.close();
	
	// Close the reading stream
	streamName.close();

	return 0;
}
