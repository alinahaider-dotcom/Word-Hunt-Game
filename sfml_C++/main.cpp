//# include <iostream>
//# include <fstream>   // from Member 3 (file handling)
//# include <SFML/Graphics.hpp>
//# include <SFML/System.hpp>
//# include <SFML/Window.hpp>
//# include <optional>
//# include <string>
//
//using namespace std;
//using namespace sf;
//
//const int N = 8;          // grid is N x N
//const int CELL = 60;      // size of each cell in pixels
//const int OFFSET_X = 380; // CHANGED: gap from the left edge to the grid (grid is on the right now)
//const int OFFSET_Y = 60;  // CHANGED: gap from the top edge to the grid
//
//const int NUM_WORDS = 5;//total words to find
//const int SIZE = 8;// grid size
//const int MAX_SELECT = 8;
//
//// ===================== MEMBER 3 FUNCTIONS =====================
//
//bool readWords(string words[], int count)
//{
//	ifstream file("words.txt");//open files read words from words.txt
//	if (!file)
//	{
//		return false;
//	}
//	for (int i = 0;i < count;i++)
//	{
//		getline(file, words[i]);
//	}
//	file.close();//close the file
//	return true;
//}
//
//
//bool selectCell(int selRow[], int selCol[], int selCount, int row, int col)
//{//add cell to 
//	if (selCount == MAX_SELECT)//this checks that user select maximum 8 cells
//	{
//		return false;
//	}
//	for (int i = 0;i < selCount;i++)//refuses if cell is already selected
//	{
//		if (selRow[i] == row && selCol[i] == col)
//		{
//			return false;
//		}
//
//	}
//
//	selRow[selCount] = row;
//	selCol[selCount] = col;
//	return true;
//}
//string buildSelectedWord(char grid[SIZE][SIZE], int selRow[], int selCol[], int selCount)
//{//return word of selected cells
//	string word = "";
//	for (int i = 0;i < selCount;i++)
//	{
//		word += grid[selRow[i]][selCol[i]];
//	}
//	return word;
//}
//int checkWord(string guess, string words[], bool found[], int count)
//{//check the words 
//	for (int i = 0;i < count;i++)
//	{
//		if (guess == words[i] && found[i] == false)
//		{
//			return i;
//		}
//
//
//	}
//	return -1;
//}
//void markCellsFound(bool cellFound[SIZE][SIZE], int selRow[], int selCol[], int selCount)
//{//mark cells of words found
//	for (int i = 0;i < selCount;i++)
//	{
//		cellFound[selRow[i]][selCol[i]] = true;
//	}
//
//}
//bool isGameWon(bool found[], int count)
//{//check if all words are found
//	for (int i = 0;i < count;i++)
//	{
//		if (found[i] == false)
//		{
//			return false;
//		}
//	}
//	return true;
//}
//int loadBestScore()
//{
//	ifstream bestS("best_score.txt");
//	if (!bestS)
//	{
//		return 0;
//
//	}
//	int best;
//	bestS >> best;//read best score from file
//	bestS.close();
//	return best;
//}
//void saveBestScore(int score)
//{
//	ofstream bestS("best_score.txt");
//	bestS << score;//write score in bestscore
//	bestS.close();
//}
//
//// ===================== MAIN (MEMBER 2) =====================
//
//int main() {
//
//	cout << "Let's start WORD HUNTING!" << endl;   // from Member 3
//
//	//Window
//	RenderWindow window(VideoMode({ 900, 600 }), "Word Hunt", Style::Titlebar | Style::Close);
//
//	// Font and Text
//	Font font;
//	if (!font.openFromFile("arial.ttf")) {
//		cout << "Could not load arial.ttf" << std::endl;
//		return 1;
//	}
//
//	char grid[N][N];
//	bool selected[N][N] = {};
//
//	// ADDED: Member 3's variables (moved here from her main)
//	string words[NUM_WORDS];
//	bool found[NUM_WORDS] = {};
//	bool cellFound[SIZE][SIZE] = {};
//	int selRow[MAX_SELECT];
//	int selCol[MAX_SELECT];
//	int selCount = 0;
//	int score = 0;
//	int bestScore = loadBestScore();
//
//	if (readWords(words, NUM_WORDS) == false)//for reading words
//	{
//		cout << "words.txt can't be opened." << endl;
//		return 0;
//	}
//
//	// placeholder letters (Member 1 will give you the real grid)
//	for (int r = 0; r < N; r++)
//		for (int c = 0; c < N; c++)
//			grid[r][c] = 'A' + (r * N + c) % 26;
//
//
//	//Game loop
//	while (window.isOpen()) {
//
//		// -------------input--------------------
//
//		while (const optional ev = window.pollEvent()) {
//
//			if (ev->is<Event::Closed>()) {
//
//				window.close();
//				break;
//			}
//
//			if (const auto* key = ev->getIf<Event::KeyPressed>())
//			{
//				if (key->code == Keyboard::Key::Escape)
//				{
//					window.close();
//					break;
//				}
//			}
//
//			if (const auto* mouse = ev->getIf< Event::MouseButtonPressed>())
//			{
//				if (mouse->button == sf::Mouse::Button::Left)
//				{
//					int x = mouse->position.x;
//					int y = mouse->position.y;
//
//					if (x >= OFFSET_X && y >= OFFSET_Y)          
//					{
//						int col = (x - OFFSET_X) / CELL;         
//						int row = (y - OFFSET_Y) / CELL;         
//
//						if (row < N && col < N)
//						{
//							if (selectCell(selRow, selCol, selCount, row, col))
//							{
//								selected[row][col] = true;
//								selCount++;
//							}
//						}
//					}
//				}
//			}
//
//			if (const auto* key = ev->getIf< Event::KeyPressed>())
//			{
//				if (key->code == Keyboard::Key::Enter)
//				{
//					string guess = buildSelectedWord(grid, selRow, selCol, selCount);
//					int index = checkWord(guess, words, found, NUM_WORDS);
//
//					if (index != -1)
//					{
//						found[index] = true;
//						markCellsFound(cellFound, selRow, selCol, selCount);
//						score++;
//						cout << "Found: " << guess << endl;          // temporary, for testing
//
//						if (isGameWon(found, NUM_WORDS))
//						{
//							cout << "You Win!" << endl;               // temporary, for testing
//							if (score > bestScore)
//							{
//								bestScore = score;
//								saveBestScore(bestScore);
//							}
//						}
//					}
//					else
//					{
//						cout << "Not a word: " << guess << endl;      // temporary, for testing
//					}
//
//					// clear the current selection
//					for (int k = 0; k < selCount; k++)
//						selected[selRow[k]][selCol[k]] = false;
//					selCount = 0;
//				}
//			}
//		}
//
//		//Update
//	//Render
//		window.clear(Color::White); //Clear Old Frame
//
//
//		//Draw Your Game
//
//		// --------------------Draw grid------------------------
//
//		for (int i = 0; i < N; i++) {
//			for (int j = 0; j < N; j++) {
//
//				// ---------cell------------
//
//				RectangleShape cell({ CELL - 2.f, CELL - 2.f }); // cell({width,height}) 
//				cell.setPosition({ float(OFFSET_X + j * CELL) , float(OFFSET_Y + i * CELL) });  // CHANGED: new offsets
//
//				if (cellFound[i][j]) {
//					cell.setFillColor({ 144, 238, 144 });   // light green
//				}
//				else if (selected[i][j]) {
//					cell.setFillColor({ 255,230,100 }); // yellow
//				}
//				else {
//					cell.setFillColor({ 230, 230, 230 }); // light grey
//				}
//
//				window.draw(cell);
//
//				// ---------letter-----------
//
//				Text letter(font);
//				letter.setString(string(1, grid[i][j]));     // the text
//				letter.setCharacterSize(28);                 // the size
//				letter.setFillColor(sf::Color::Black);       // the color
//
//
//				// center the letter inside the cell
//				FloatRect b = letter.getLocalBounds();
//				letter.setOrigin({ b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f });
//				letter.setPosition({ float(OFFSET_X + j * CELL + CELL / 2), float(OFFSET_Y + i * CELL + CELL / 2) });  // CHANGED: new offsets
//				window.draw(letter);
//			}
//		}
//
//		// -----------heading---------------
//
//		Text heading(font);
//		heading.setString("Find these words:");
//		heading.setCharacterSize(26);
//		heading.setFillColor(Color::Green);
//		heading.setPosition({ 40.f, 60.f });                
//		window.draw(heading);
//
//		// -------------WORD LIST--------------
//
//		for (int w = 0; w < NUM_WORDS; w++)
//		{
//			Text wordText(font);
//			wordText.setString(words[w]);
//			wordText.setCharacterSize(20);
//			wordText.setPosition({ 40.f, 110.f + w * 50.f });   
//
//			if (found[w])
//			{
//				wordText.setFillColor(Color(0, 160, 0));   // dark green
//				wordText.setStyle(Text::StrikeThrough);    // crossed out
//			}
//			else
//			{ 
//				wordText.setFillColor(Color::Blue);
//			}
//
//			window.draw(wordText);
//		}
//
//		//Display
//
//		window.display(); //Tells the aap that window is done drawing
//
//	}
//
//	//end of application
//	return 0;
//
//}