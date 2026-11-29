// 문제: https://www.codetree.ai/ko/frequent-problems/samsung-sw/problems/a-little-sea-turtles-big-adventure/description
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int nowTurn = 1;
int dr[4] = { 0, 1, 0, -1 }; // 우, 하, 좌, 상
int dc[4] = { 1, 0, -1, 0 };

int N, M, K;
vector<vector<int>> Map; // 0(아무것도 없음) 1(산호초), 2(화석)
vector<vector<int>> Map_Volcano; // index로 기록 (default = -1)
vector<vector<int>> Map_Turtle; // 맵에 존재하는 거북이 위치 (1로 기록)
vector<vector<int>> Map_Heat; // 열기 기록

struct TURTLE
{
	int row;
	int col;
	bool death = false;

	bool arrive = false;
	int arriveTime = -1;
};
vector<TURTLE> Turtle;
int cntFinishTurtle = 0; // 화석이 되었거나 도착한 거북이 수

struct VOLCANO
{
	int row;
	int col;
	int limitP;
	int nowMagma = 0;
	bool boomb = false;
};
vector<VOLCANO> Volcano;

void Input()
{
	cin >> N >> M >> K;

	Map.resize(N, vector<int>(N));
	Map_Turtle.resize(N, vector<int>(N));
	Map_Heat.resize(N, vector<int>(N));
	for (int i = 0; i < N; i++)
	{
		for (int j = 0; j < N; j++) cin >> Map[i][j];
	}

	Turtle.resize(M);
	for (int i = 0; i < M; i++)
	{
		cin >> Turtle[i].row >> Turtle[i].col;
		Map_Turtle[Turtle[i].row][Turtle[i].col] = 1;
	}

	Volcano.resize(K);
	Map_Volcano.resize(N, vector<int>(N, -1));
	for (int i = 0; i < K; i++)
	{
		cin >> Volcano[i].row >> Volcano[i].col >> Volcano[i].limitP;
		Map_Volcano[Volcano[i].row][Volcano[i].col] = i;
	}
}

vector<vector<int>> startDir;
int FindMoveDir(int row, int col)
{
	startDir.assign(N, vector<int>(N, -1));
	startDir[row][col] = 100; // 시작 위치

	queue<pair<int, int>> que;
	for (int i = 0; i < 4; i++)
	{
		int NR = row + dr[i];
		int NC = col + dc[i];

		if (NR < 0 || NR >= N || NC < 0 || NC >= N) continue;
		if (Map[NR][NC] == 1 || Map[NR][NC] == 2) continue;
		if (Map_Turtle[NR][NC] > 0) continue;

		que.push({ NR, NC });
		startDir[NR][NC] = i;
	} // 시작 위치 기록

	if (que.empty()) return -1;
	bool flag = false;

	while (!que.empty())
	{
		int R = que.front().first;
		int C = que.front().second;
		que.pop();

		for (int i = 0; i < 4; i++)
		{
			int NR = R + dr[i];
			int NC = C + dc[i];

			if (NR < 0 || NR >= N || NC < 0 || NC >= N) continue;
			if (Map[NR][NC] == 1 || Map[NR][NC] == 2) continue;
			if (Map_Turtle[NR][NC] > 0) continue;
			if (startDir[NR][NC] >= 0) continue; // 이미 들린 곳일 경우

			startDir[NR][NC] = startDir[R][C];
			if (NR == N - 1 && NC == N - 1)
			{
				flag = true;
				break;
			}
			que.push({ NR, NC });
		}
		if (flag) break;
	}

	return startDir[N - 1][N - 1];
}

void TurtleMove()
{
	for (int i = 0; i < M; i++)
	{
		if (Turtle[i].death || Turtle[i].arrive) continue;

		int row = Turtle[i].row;
		int col = Turtle[i].col;
		int moveDir = FindMoveDir(row, col);

		if (moveDir == -1) continue; // 움직일 수 없음

		Map_Turtle[row][col]--;
		row += dr[moveDir];
		col += dc[moveDir];

		if (row == N - 1 && col == N - 1)
		{
			Turtle[i].arrive = true;
			Turtle[i].arriveTime = nowTurn;
			cntFinishTurtle++;
			continue;
		}

		Map_Turtle[row][col]++;
		Turtle[i].row = row;
		Turtle[i].col = col;
	}
}

void VolcanoUp()
{
	for (int i = 0; i < K; i++)
	{
		Volcano[i].nowMagma += 10;
	}
}

void Boomb(int row, int col, int index)
{
	if (Volcano[index].boomb) return;
	Volcano[index].boomb = true;

	for (int i = 0; i < 4; i++)
	{
		int R = row;
		int C = col;
		int P = Volcano[index].limitP;

		while (P > 0)
		{
			R += dr[i];
			C += dc[i];
			if (R < 0 || R >= N || C < 0 || C >= N) break;
			if (Map[R][C] == 1) break;

			P = P / 2;
			if (P <= 0) break;
			Map_Heat[R][C] += P;

			if (Map_Volcano[R][C] >= 0) // 다른 화산이 있는 경우
			{
				int nextIndex = Map_Volcano[R][C];
				if (Volcano[nextIndex].boomb) continue;

				if (Volcano[nextIndex].nowMagma + Map_Heat[R][C] >= Volcano[nextIndex].limitP) // 연쇄작용
				{
					Map_Heat[R][C] += Volcano[nextIndex].limitP;
					Boomb(R, C, nextIndex);
				}
			}
		}
	}
}

void VolcanoBoomb()
{
	for (int i = 0; i < K; i++)
	{
		if (Volcano[i].boomb) continue;
		if (Volcano[i].nowMagma < Volcano[i].limitP) continue;

		int row = Volcano[i].row;
		int col = Volcano[i].col;

		Map_Heat[row][col] += Volcano[i].limitP;
		Boomb(row, col, i);
	}

	for (int i = 0; i < M; i++)
	{
		if (Turtle[i].arrive || Turtle[i].death) continue;

		int row = Turtle[i].row;
		int col = Turtle[i].col;

		if (Map_Heat[row][col] >= 20)
		{
			Turtle[i].death = true;
			cntFinishTurtle++;
			Map[row][col] = 2;
		}
	}
}

void VolcanoClear()
{
	for (int i = 0; i < K; i++)
	{
		if (Volcano[i].boomb)
		{
			Volcano[i].nowMagma = 0;
			Volcano[i].boomb = false;
		}
	}
	Map_Heat.assign(N, vector<int>(N, 0));
}

void Solution()
{
	TurtleMove();
	VolcanoUp();
	VolcanoBoomb();
	VolcanoClear();
}

int main()
{
	Input();

	while (1)
	{
		Solution();
		if (cntFinishTurtle >= M) break;

		nowTurn++;
		if (nowTurn > 100) break;
	}

	for (int i = 0; i < M; i++) cout << Turtle[i].arriveTime << '\n';
	return 0;
}