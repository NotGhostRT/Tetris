#include <iostream>
#include <vector>
#include <Windows.h> // 
#include <conio.h> // для ввода
#include <random> // для рандома
#include <time.h> // для рандома
#include <fstream>
#include <string>

using namespace std;

struct block {
	vector<vector<int>> rotate_4;
	vector<vector<int>> rotate_1;
	vector<vector<int>> rotate_2;
	vector<vector<int>> rotate_3;
	vector<vector<int>> current;
	int rotation = 1;
};


block move_down(block object) {
	for (int x = 0; x < 4; x++) {
		object.current[x][1] += 1;
	}
	return object;
}

block move_left(block object) {
	if (min(min(object.current[0][0], object.current[1][0]), min(object.current[2][0], object.current[3][0])) > 0) {
		for (int x = 0; x < 4; x++) {
			object.current[x][0] -= 1;
		}
	}
	return object;
}

block move_right(block object) {
	if (max(max(object.current[0][0], object.current[1][0]), max(object.current[2][0], object.current[3][0])) < 9) {
		for (int x = 0; x < 4; x++) {
			object.current[x][0] += 1;
		}	
	}
	return object;
}

block rotate_block(block object) {
	if (object.rotation < 4) {
	object.rotation += 1;
	}
	else {
		object.rotation = 1;
	}
	
	switch (object.rotation)
	{
	case 1: 
		for (int x = 0; x < 4; x++) {
			for (int y = 0; y < 2; y++)
			{
				object.current[x][y] += object.rotate_4[x][y];
			}
		}
		break;

	case 2: 
		for (int x = 0; x < 4; x++) {
			for (int y = 0; y < 2; y++)
			{
				object.current[x][y] += object.rotate_1[x][y];
			}
		}
		break;
	case 3: 
		for (int x = 0; x < 4; x++) {
			for (int y = 0; y < 2; y++)
			{
				object.current[x][y] += object.rotate_2[x][y];
			}
		}
		break;
	case 4: 
		for (int x = 0; x < 4; x++) {
			for (int y = 0; y < 2; y++)
			{
				object.current[x][y] += object.rotate_3[x][y];
			}
		}
		break;
	}

	return object;
}

block create_block() {
	block new_block;

	int id = 1 + rand() % 7;
	switch (id) 
	{
	case 1: 
		new_block.current = { {4,1} , {4,0}, {5,1}, {5,0} };
		new_block.rotate_1 = { {0,0} , {0,0}, {0,0}, {0,0} };
		new_block.rotate_2 = new_block.rotate_1;
		new_block.rotate_3 = new_block.rotate_1;
		new_block.rotate_4 = new_block.rotate_1;
		break;;
	case 2: 
		new_block.current = { {4,0} , {4,1}, {5,0}, {3,1} };
		new_block.rotate_1 = { {0,0} , {0,0}, {0,1}, {2,1} };
		new_block.rotate_2 = { {0,0} , {0,0}, {0,-1}, {-2,-1} }; 
		new_block.rotate_3 = new_block.rotate_1;
		new_block.rotate_4 = new_block.rotate_2;
		break;
	case 3: 
		new_block.current = { {4,1} , {4,0}, {5,1}, {3,0} };
		new_block.rotate_1 = { {0,0} , {0,0}, {0,-1}, {2,-1} }; 
		new_block.rotate_2 = { {0,0} , {0,0}, {0,1}, {-2,1} };
		new_block.rotate_3 = new_block.rotate_1;
		new_block.rotate_4 = new_block.rotate_2;
		break;
	case 4:
		new_block.current = { {5,3} , {5,2}, {5,1}, {5,0} };
		new_block.rotate_1 = { {-1,-1} , {0,0}, {1,1}, {2,2} };
		new_block.rotate_2 = { {1,1} , {0,0}, {-1,-1}, {-2,-2} };
		new_block.rotate_3 = new_block.rotate_1;
		new_block.rotate_4 = new_block.rotate_2;
		break;
	case 5:
		new_block.current = { {4,1} , {5,1}, {6,1}, {5,0} };
		new_block.rotate_1 = { {1,-1} , {0,0}, {-1,1}, {1,1} }; 
		new_block.rotate_2 = { {1,1} , {0,0}, {-1,-1}, {-1,1} };
		new_block.rotate_3 = { {-1,1} , {0,0}, {1,-1}, {-1,-1} };
		new_block.rotate_4 = { {-1,-1} , {0,0}, {1,1}, {1,-1} };
		break;
	case 6:
		new_block.current = { {4,0} , {4,1}, {5,1}, {6,1} };
		new_block.rotate_1 = { {2,0} , {1,-1}, {0,0}, {-1,1} };
		new_block.rotate_2 = { {0,2} , {1,1}, {0,0}, {-1,-1} }; 
		new_block.rotate_3 = { {-2,0} , {-1,1}, {0,0}, {1,-1} }; 
		new_block.rotate_4 = { {0,-2} , {-1,-1}, {0,0}, {1,1} };
		break;
	case 7:
		new_block.current = { {6,0}, {6,1}, { 5,1 }, { 4,1 } };
		new_block.rotate_1 = { {-2,0} , {-1,1}, {0,0}, {1,-1} };
		new_block.rotate_2 = { {0,2} , {-1,-1}, {0,0}, {1,1} };
		new_block.rotate_3 = { {2,0} , {1,-1}, {0,0}, {-1,1} };
		new_block.rotate_4 = { {0,-2} , {1,1}, {0,0}, {-1,-1} };
		break;
	}
	return new_block;
}

block input(char a, block square) {
	switch (a) {
	case '7':
		if (min(square.current[0][0], square.current[1][0], square.current[2][0], square.current[3][0]) != 0) {
			return move_left(square);
		}
		else {
			break;
		}
	case '9':
		if (max(square.current[0][0], square.current[1][0], square.current[2][0], square.current[3][0]) != 10) {
			return move_right(square);
		}
		else {
			break;
		}
	case '8':
		return rotate_block(square);
	case '4':
		break;
	}
	return square;
}

void add_block(block object, string status[10][21]) {
	for (int x = 0; x < 4; x++) {
		status[object.current[x][0]][object.current[x][1]] = "[ ]";
	}
}


void clear_field(string status[10][21]) {
	for (int i = 0; i < 21; i++) {
		for (int j = 0; j < 10; j++) {
			status[j][i] = " . ";
		}
	}
}

bool check_collision(block square, string stopped[10][21]) {
	int maximal = max(square.current[0][1], square.current[1][1], square.current[2][1], square.current[3][1]);
	if (stopped[square.current[0][0]][square.current[0][1] + 1] == "[ ]" or
		stopped[square.current[1][0]][square.current[1][1] + 1] == "[ ]" or
		stopped[square.current[2][0]][square.current[2][1] + 1] == "[ ]" or
		stopped[square.current[3][0]][square.current[3][1] + 1] == "[ ]" or 
		(maximal + 1) == 20) {
		return true;
	}
	else {
		return false;
	}
}

int check_rows(string stopped[10][21]) {
	for (int y = 0; y < 21; y++) {
		bool full = true;
		for (int x = 0; x < 10; x++) {
			if (stopped[x][y] != "[ ]") {
				full = false;
				break;
			}
		}
		if (full) {
			for (int j = y; j > 0; j--) {
				for (int x = 0; x < 10; x++) {
					stopped[x][j] = stopped[x][j - 1];
				}
			}
			for (int x = 0; x < 10; x++) {
				stopped[x][0] = " . ";
			}
			return 100;
			y--;
		}
	}
	return 0;
}


void draw_field(string status[10][21], string stopped[10][21]) {
	cout << "\n";
	for (int i = 0; i < 21; i++) {
		for (int j = 0; j < 10; j++) {
			if (i < 20) {
				if (j == 0) {
					cout << " \t\t\t\t<! ";
				}
				if (stopped[j][i] == "[ ]") {
					cout << stopped[j][i];
				}
				else {
					cout << status[j][i];
				}
				if (j == 9) {
					cout << " !> ";
					cout << "\n";
				}
			} 
			else {
				if (j == 0) {
					cout << " \t\t\t\t<! ";
				}
				cout << "===";
				if (j == 9) {
					cout << " !> ";
					cout << "\n";
				}
			}
		}
	}
}

int compare_scores(int scores, int max_scores) {
	if (scores > max_scores) {
		return scores;
	}
	else {
		return max_scores;
	}
}

void save_progress(int max_score) {
	fstream file("Max_Score.txt");
	if (file.is_open()) {
		file << max_score << endl;
		file.close();
	}
}

int set_max_score() {
	string line;
	fstream file("Max_Score.txt");
	if (file.is_open() == false) {
		return 0;
	}
	else {
		if (getline(file, line)) {
			int score = stoi(line);
			return score;
		}
	}
	file.close();
}

int main() {

	srand(time(0));
	SetConsoleCP(1251); 
	SetConsoleOutputCP(1251);

	int score = 0;
	int max_score = 0;	
	max_score = set_max_score();
	string status[10][21];
	string stopped[10][21];
	bool game_on = true;

	setlocale(LC_ALL, "Russian");
	for (int i = 0; i < 21; i++) {
		for (int j = 0; j < 10; j++) {
			status[j][i] = " . ";
		}
	}

	block square = create_block();
	add_block(square, status);
	draw_field(status, stopped);
	while (game_on == true) {
		max_score = compare_scores(score, max_score);
		cout << "\n\t\t\t\tОЧКИ: " << score << "\n" "\n\t\t\t\tМАКС. ОЧКИ: " << max_score;
		if (check_collision(square, stopped) == true) {
			add_block(square, stopped);
			square = create_block();
			score += check_rows(stopped);
		}
		char a = _getch();
		square = input(a, square);
		system("cls");
		clear_field(status);
		if (check_collision(square, stopped) == true) {
			square = create_block();
		}
		square = move_down(square);
		add_block(square, status);
		draw_field(status, stopped);
		save_progress(max_score);
	}
}