#define _CRT_SECURE_NO_WARNINGS
#include "resource.h"
#include <windows.h>
#include <stdio.h>
#include<time.h>


#define WM_NewBlock WM_USER + 1
#define YES 1
#define NO 0
#define SUCCESS 1
#define FAIL 0
#define ON 1
#define OFF 0
#define ALIVE 1
#define DEAD 0


// 전체 블록 모양
int Block[7][4][4][4] = {0, 1, 0, 0,
						 0, 1, 0, 0,
						 0, 1, 0, 0,
					     0, 1, 0, 0,  

					     0, 0, 0, 0,
					     1, 1, 1, 1,
					     0, 0, 0, 0,
					     0, 0, 0, 0,  

					     0, 1, 0, 0,
					     0, 1, 0, 0,
					     0, 1, 0, 0,
				   	     0, 1, 0, 0,  

					     0, 0, 0, 0,
					     1, 1, 1, 1,
					     0, 0, 0, 0,
					     0, 0, 0, 0,

						 0, 1, 0, 0,
						 0, 1, 0, 0,
						 1, 1, 0, 0,
						 0, 0, 0, 0,

						 1, 1, 1, 0,
						 0, 0, 1, 0,
						 0, 0, 0, 0,
						 0, 0, 0, 0,

						 1, 1, 0, 0,
						 1, 0, 0, 0,
						 1, 0, 0, 0,
						 0, 0, 0, 0,

						 0, 0, 0, 0,
						 1, 0, 0, 0,
						 1, 1, 1, 0,
						 0, 0, 0, 0,

						 1, 0, 0, 0,
						 1, 0, 0, 0,
						 1, 1, 0, 0,
						 0, 0, 0, 0,

						 0, 0, 0, 0,
						 0, 0, 1, 0,
						 1, 1, 1, 0,
						 0, 0, 0, 0,

						 1, 1, 0, 0,
						 0, 1, 0, 0,
						 0, 1, 0, 0,
						 0, 0, 0, 0,

						 1, 1, 1, 0,
						 1, 0, 0, 0,
						 0, 0, 0, 0,
						 0, 0, 0, 0,

						 0, 0, 0, 0,
						 0, 1, 0, 0,
						 1, 1, 1, 0,
						 0, 0, 0, 0,

						 0, 1, 0, 0,
						 1, 1, 0, 0,
						 0, 1, 0, 0,
						 0, 0, 0, 0,

						 1, 1, 1, 0,
						 0, 1, 0, 0,
						 0, 0, 0, 0,
						 0, 0, 0, 0,

						 1, 0, 0, 0,
						 1, 1, 0, 0,
						 1, 0, 0, 0,
						 0, 0, 0, 0,

						 1, 0, 0, 0,
						 1, 1, 0, 0,
						 0, 1, 0, 0,
						 0, 0, 0, 0,

						 0, 1, 1, 0,
						 1, 1, 0, 0,
						 0, 0, 0, 0,
						 0, 0, 0, 0,

						 1, 0, 0, 0,
						 1, 1, 0, 0,
						 0, 1, 0, 0,
						 0, 0, 0, 0,

						 0, 1, 1, 0,
						 1, 1, 0, 0,
						 0, 0, 0, 0,
						 0, 0, 0, 0,

						 0, 1, 0, 0,
						 1, 1, 0, 0,
						 1, 0, 0, 0,
						 0, 0, 0, 0,

						 1, 1, 0, 0,
						 0, 1, 1, 0,
						 0, 0, 0, 0,
						 0, 0, 0, 0,

						 0, 1, 0, 0,
						 1, 1, 0, 0,
						 1, 0, 0, 0,
						 0, 0, 0, 0,

						 1, 1, 0, 0,
						 0, 1, 1, 0,
						 0, 0, 0, 0,
						 0, 0, 0, 0,

						 1, 1, 0, 0,
						 1, 1, 0, 0,
						 0, 0, 0, 0,
						 0, 0, 0, 0,

						 1, 1, 0, 0,
						 1, 1, 0, 0,
						 0, 0, 0, 0,
						 0, 0, 0, 0,

						 1, 1, 0, 0,
						 1, 1, 0, 0,
						 0, 0, 0, 0,
						 0, 0, 0, 0,

						 1, 1, 0, 0,
						 1, 1, 0, 0,
						 0, 0, 0, 0,
						 0, 0, 0, 0}; 

// 배경의 배열
int BackGround[21][12];

// 타임 OFF
BOOL bTime = OFF;
// 블록의 수(종류)
int BlockNum;
// 블록의 회전
int RotateNum;
// 현재의 블록 좌표
int NowX, NowY;
// 다음 블록의 수(종류)
int NextBlockNum;
int NextBlockNum2;
// 블록의 한 줄이 다 채워졌을 경우 (점수)
int FullLineNum;
// 게임을 진행할지 결정
int PlayerState;
int ghostY;
int Holdblock = -1;
bool holdUsed = FALSE;

int Level_num=1;
int Score_num=0;
int Line_num=0;

HWND g_hWnd;

// 배경의 배열 초기화 함수
void InitBackGround(void);

// 배경을 그리는 함수
void DrawBackGround(void);

// 블록을 그리는 함수
void DrawBlock(void);

// 블록을 지우는 함수
void EraseBlock(void);

// 다음 블록을 그리는 함수
void DrawNextBlock(void);

// 블록이 움직일 수 있는지를 체크하는 함수
BOOL BlockCanMove(int x, int y);

// 블록을 왼쪽으로 움직이는 함수
void LeftMove(void);

// 블록을 오른쪽으로 움직이는 함수
void RightMove(void);

// 블록을 회전하는 함수
void Rotate(void);

// 블록을 아래로 움직이는 함수
BOOL DownMove(void);

// 배경의 배열을 업데이트하는 함수
void UpdateBackGround(void);

// 블록의 한 줄이 꽉 찼는지를 체크
void CheckFullLine(void);

// 블록의 한 줄이 꽉 차면 지우는 함수
void EraseFullLine(int);

//시간 지나면 장애물 올라오는 함수
void Obstacle(void);

//홀드 블록 함수
int HoldBlock();

void EraseBackGround();


LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInstance,
				HINSTANCE hPrevInstance,
				LPSTR lpCmdLine,
				int nShowCmd)
{
	MSG mSg;

	WCHAR szTitle[] = L"테트리스";
	WCHAR szClass[] = L"Class";


	HICON hIcon1;   
	HICON hIcon2;   

	hIcon1 = LoadIcon(NULL, IDI_QUESTION);

	hIcon2 = LoadIcon(hInstance, MAKEINTRESOURCE(101));

	WNDCLASSEX WndEx;

	WndEx.cbSize = sizeof(WndEx);

	WndEx.style = NULL;

	WndEx.lpfnWndProc = WndProc;

	WndEx.cbClsExtra = 0;

	WndEx.cbWndExtra = 0;

	WndEx.hInstance = hInstance;

	WndEx.hIcon = LoadIcon(NULL, L"IDI_ICON");

	WndEx.hCursor = LoadCursor(NULL, IDC_ARROW);

	WndEx.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);

	WndEx.lpszMenuName = /*L"IDR_MENU"*/MAKEINTRESOURCE(IDR_MENU);

	WndEx.lpszClassName = szClass;

	WndEx.hIconSm = LoadIcon(hInstance, /*L"IDI_ICON"*/MAKEINTRESOURCE(IDI_ICON));


	RegisterClassEx(&WndEx);


	g_hWnd = CreateWindowEx(NULL,				
					szClass,					
					szTitle,					
					WS_OVERLAPPEDWINDOW,		
					0,							
					0,							
					800,						
					600,	
					NULL,		
					NULL,			
					hInstance,			
					NULL);		

	
	ShowWindow(g_hWnd, nShowCmd);
	UpdateWindow(g_hWnd);

	
	while (TRUE)
	{
		if (PeekMessage(&mSg, NULL, 0, 0, PM_NOREMOVE))
		{
			if (!GetMessage(&mSg, NULL, 0, 0))
				break;

			TranslateMessage(&mSg);
			
			DispatchMessage(&mSg);
		}
	}
	return mSg.wParam;
}


LRESULT CALLBACK WndProc(HWND hWnd,
					UINT uMsg,
					WPARAM wParam,
					LPARAM lParam)
#define OBSTACLE_TIMER_ID 100
{
	srand(clock());

	switch (uMsg)
	{
		case WM_COMMAND:
			
			switch (LOWORD(wParam))
			{
				case FILE_START:
					if (PlayerState == DEAD)
					{
						InitBackGround();
						DrawBackGround();
						
						PlayerState = ALIVE;
						
						NextBlockNum = rand() % 7;
						NextBlockNum2 = rand() % 7;
						
						FullLineNum = 0;

					
						SendMessage(hWnd, WM_NewBlock, 0, 0);
					}

					if (bTime == ON)
					{
						KillTimer(hWnd, 3);
						bTime = OFF;
					}
					else
					{
						SetTimer(hWnd, 3, 1000, NULL); 
						
						bTime = ON;
					}
					break;

				case FILE_RESTART:
				{
					InitBackGround();
					DrawBackGround();
					
					PlayerState = ALIVE;
					
					NextBlockNum = rand() % 7;
					NextBlockNum2 = rand() % 7;
					
					FullLineNum = 0;

					
					SendMessage(hWnd, WM_NewBlock, 0, 0);

					SetTimer(hWnd, 3, 1000, NULL); 
					SetTimer(g_hWnd, 4, 1000, NULL);
					SetTimer(g_hWnd, OBSTACLE_TIMER_ID, 10000, NULL);

					
					bTime = ON;
					break;
				}
				case FILE_EXIT:
					DestroyWindow(hWnd);
					break;
			}
			return FALSE;

		
		case WM_NewBlock:
			NowX = 3;
			NowY = 0;
			
			RotateNum = 0;
			
			BlockNum = NextBlockNum;
			NextBlockNum = rand() % 7;
			NextBlockNum = NextBlockNum2;

			NextBlockNum2 = rand() % 7;

			DrawBlock();
			DrawNextBlock();

			if (!BlockCanMove(NowX, NowY))
				PlayerState = DEAD;

			return FALSE;

		
		case WM_KEYDOWN:
			switch (LOWORD(wParam))
			{
				case VK_LEFT:
					LeftMove();
					break;
				
				case VK_RIGHT:
					RightMove();
					break;
				
				case VK_UP:
					Rotate();
					EraseBackGround();
					DrawBlock();
					DrawBackGround();
					break;
			
				case VK_DOWN:
					DownMove();
					break;
			
				case VK_SPACE:
					while ( DownMove() );
					break;
				case VK_BACK:
					if (PlayerState == ALIVE)
					{
						Obstacle();
						EraseBackGround();
						DrawBlock();
						DrawBackGround();
					}
					
					break;
				case WM_TIMER:
					Obstacle();
					break;
				case VK_RETURN:
					HoldBlock();
					break;
			}

			return FALSE;

		case WM_TIMER:
			
			if (PlayerState == ALIVE)
				DownMove();
			else
			{
				if (bTime == ON)
				{
					bTime = OFF;
					
					KillTimer(hWnd, 3);
				}
			}

			return FALSE;

		case WM_DESTROY:
			if (bTime == ON)
				
				KillTimer(hWnd, 3);

			PostQuitMessage(0);

			return FALSE;
	}
	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

// 배경의 배열 초기화 함수
void InitBackGround()
{
	InvalidateRect(g_hWnd, NULL, TRUE);
	UpdateWindow(g_hWnd);

	
	for (int row = 0; row < 21; row++)
		for (int col = 0; col < 12; col++)
		{
			BackGround[row][col] = 0;
		}

	for (int row = 0; row < 21; row++)
		for (int col = 0; col < 12; col++)
		{
			if (row == 20)
				BackGround[row][col] = 2;

			else if (col == 0)
				BackGround[row][col] = 2;
			
			else if (col == 11)
				BackGround[row][col] = 2;
			
			else
				BackGround[row][col] = 0;
		}
}

// 배경을 그리는 함수
void DrawBackGround()
{
	HDC hDC = GetDC(g_hWnd);
	
	HPEN hPen, hOldPen;

	HBRUSH hBrush, hOldBrush;
	int x, y;


	hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));

	hBrush = CreateSolidBrush(RGB(0, 175, 233));

	hOldPen = (HPEN)SelectObject(hDC, hPen);
	
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

	for(int row = 0; row < 21; row++) 
		for (int col = 0; col < 12; col++) 	
			if (BackGround[row][col] == 2)
			{
				x = 90 + col * 20;	
				y = row * 20;
				
				Rectangle(hDC, x, y, x + 20, y + 20);
			}

	SelectObject(hDC, hOldPen);
	SelectObject(hDC, hOldBrush);

	DeleteObject(hPen);
	DeleteObject(hBrush);

	ReleaseDC(g_hWnd, hDC);

	hDC = GetDC(g_hWnd);

	hPen = CreatePen(PS_SOLID, 1, RGB(0,0, 0));
	hBrush = CreateSolidBrush(RGB(200, 200, 200));

	hOldPen = (HPEN)SelectObject(hDC, hPen);
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);


	for (int row = 0; row < 21; row++) 
		for (int col = 0; col < 12; col++)	
			if (BackGround[row][col] == 1)
			{
				x = 90 + col * 20;		
				y = row * 20;

				Rectangle(hDC, x, y, x + 20, y + 20);
			}

	SelectObject(hDC, hOldPen);
	SelectObject(hDC, hOldBrush);

	DeleteObject(hPen);
	DeleteObject(hBrush);

	ReleaseDC(g_hWnd, hDC);
}

// 블록을 그리는 함수
void DrawBlock()
{
	HDC hDC = GetDC(g_hWnd);
	
	HPEN hPen, hOldPen;
	
	HBRUSH hBrush, hOldBrush;
	int x, y;

	ghostY = NowY;
	while (BlockCanMove(NowX, ghostY + 1))
		ghostY++;

	hPen = CreatePen(PS_SOLID, 1, RGB(200, 200, 200));
	
	hBrush = CreateSolidBrush(RGB(0, 0, 0));

	hOldPen = (HPEN)SelectObject(hDC, hPen);
	
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
	
	for (int row = 0; row < 4; row++)
		for (int col = 0; col < 4; col++)
			if (Block[BlockNum][RotateNum][row][col] == 1)
			{
				x = 110 + NowX * 20 + col * 20;
				y = ghostY * 20 + row * 20;
				Rectangle(hDC, x, y, x + 20, y + 20);
			}

	
	SelectObject(hDC, hOldPen);
	SelectObject(hDC, hOldBrush);

	DeleteObject(hPen);
	DeleteObject(hBrush);

	ReleaseDC(g_hWnd, hDC);

	hDC = GetDC(g_hWnd);

	hPen = CreatePen(PS_SOLID, 1, RGB(0,0,0));
	
	hBrush = CreateSolidBrush(RGB(200, 200, 200));

	hOldPen = (HPEN)SelectObject(hDC, hPen);
	
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

	for (int row = 0; row < 4; row++) 
		for (int col = 0; col < 4; col++)
			if (Block[BlockNum][RotateNum][row][col] == 1)
			{
				x = 110 + NowX * 20 + col * 20; 
				y = NowY * 20 + row * 20;     
			
				Rectangle(hDC, x, y, x + 20, y + 20);
			}

	hOldPen = (HPEN)SelectObject(hDC, hPen);
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
	
	SelectObject(hDC, hOldPen);
	SelectObject(hDC, hOldBrush);

	DeleteObject(hPen);
	DeleteObject(hBrush);

	ReleaseDC(g_hWnd, hDC); 
}

// 블록을 지우는 함수
void EraseBlock()
{
	HDC hDC = GetDC(g_hWnd);

	HPEN hPen, hOldPen;

	HBRUSH hBrush, hOldBrush;
	int x, y;


	hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	
	hBrush = CreateSolidBrush(RGB(0, 0, 0));

	hOldPen = (HPEN)SelectObject(hDC, hPen);
	
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

	for (int row = 0; row < 4; row++)
		for (int col = 0; col < 4; col++)
			if (Block[BlockNum][RotateNum][row][col] == 1)
			{
				x = 110 + NowX * 20 + col * 20;
				y = ghostY * 20 + row * 20;
				Rectangle(hDC, x, y, x + 20, y + 20);
			}

	
	for(int row = 0; row < 4; row++) 
		for(int col = 0; col < 4; col++) 
			if (Block[BlockNum][RotateNum][row][col]) 
			{
				x = 110 + NowX * 20 + col * 20; 
				y = NowY * 20 + row * 20;      

				Rectangle(hDC, x, y, x + 20, y + 20);
			}
	
	SelectObject(hDC, hOldPen);
	SelectObject(hDC, hOldBrush);

	DeleteObject(hPen);
	DeleteObject(hBrush);

	ReleaseDC(g_hWnd, hDC);
}

// 다음 블록을 그리는 함수
void DrawNextBlock()
{
	HDC hDC;
	HPEN hPen, hOldPen;
	HBRUSH hBrush, hOldBrush;

	int x, y;

	hDC = GetDC(g_hWnd);
	SetBkColor(hDC, RGB(0, 0, 0));
	SetTextColor(hDC, RGB(255, 255, 255));

	TextOut(hDC, 430, 40, TEXT("Next1"), 5);
	TextOut(hDC, 610, 40, TEXT("Next2"), 5);
	TextOut(hDC, 430, 230, TEXT("Hold"), 4);

	WCHAR Level[100];
	WCHAR Score[100];
	WCHAR Line[100];

	_swprintf(Level, TEXT("Level : %d"), Level_num);
	_swprintf(Score, TEXT("Score : %d"), Score_num);
	_swprintf(Line, TEXT("Line : %d"), Line_num);

	TextOut(hDC, 580, 230, Level, lstrlen(Level));
	TextOut(hDC, 580, 270, Score, lstrlen(Score));
	TextOut(hDC, 580, 310, Line, lstrlen(Line));
	ReleaseDC(g_hWnd, hDC);

	hPen = CreatePen(PS_SOLID, 1, RGB(200, 200, 200));

	hBrush = CreateSolidBrush(RGB(0, 0, 0));

	hDC = GetDC(g_hWnd);

	hOldPen = (HPEN)SelectObject(hDC, hPen);
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

	
	
	Rectangle(hDC, 400, 60, 550, 215);
	Rectangle(hDC, 570, 60, 720, 215);
	Rectangle(hDC, 400, 250, 550, 395);

	
	SelectObject(hDC, hOldPen);
	SelectObject(hDC, hOldBrush);
	
	DeleteObject(hPen);
	DeleteObject(hBrush);
	
	ReleaseDC(g_hWnd, hDC);

	hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));

	hBrush = CreateSolidBrush(RGB(0, 175, 233));

	hDC = GetDC(g_hWnd);

	hOldPen = (HPEN)SelectObject(hDC, hPen);
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);


	
		for (int row = 0; row < 4; row++) 
			for (int col = 0; col < 4; col++) 
			{
				if (Block[NextBlockNum][RotateNum][row][col]) 
				{
					x = 430 + col * 20;		
					y = 70 + row * 20;      
					
					Rectangle(hDC, x, y, x + 20, y + 20);
				}
			}

		for (int row = 0; row < 4; row++) 
			for (int col = 0; col < 4; col++) 
			{
				if (Block[NextBlockNum2][RotateNum][row][col]) 
				{
					x = 610 + col * 20;		 
					y = 70 + row * 20;       
		
					Rectangle(hDC, x, y, x + 20, y + 20);
				}
			}

		for (int row = 0; row < 4; row++) 
			for (int col = 0; col < 4; col++) 
			{
				if (Block[Holdblock][RotateNum][row][col]) 
				{
					x = 430 + col * 20;		 
					y = 260 + row * 20;  
					
					Rectangle(hDC, x, y, x + 20, y + 20);
				}
			}

	SelectObject(hDC, hOldPen);

	SelectObject(hDC, hOldBrush);


	DeleteObject(hPen);
	DeleteObject(hBrush);

	ReleaseDC(g_hWnd, hDC);
}

// 블록이 움직일 수 있는지를 체크하는 함수
BOOL BlockCanMove(int x, int y)
{
	int check = 0;

	int row, col;

	for (row = 0; row < 4; row++) 
		for (col = 0; col < 4; col++) 
			if (Block[BlockNum][RotateNum][row][col]) 
				check += BackGround[y + row][x + col + 1]; 

	if (check == 0)
		return YES;
	else
		return NO;
}

// 블록을 왼쪽으로 움직이는 함수
void LeftMove()
{
	if (PlayerState == DEAD)
		return;

	if (BlockCanMove(NowX - 1, NowY))
	{
		EraseBlock();

		NowX--;

		DrawBlock();
	}
}

// 블록을 오른쪽으로 움직이는 함수
void RightMove()
{
	if (PlayerState == DEAD)
		return;

	if (BlockCanMove(NowX + 1, NowY))
	{
		EraseBlock();
	
		NowX++;
	
		DrawBlock();
	}
}

// 블록을 회전하는 함수
void Rotate()
{
	if (PlayerState == DEAD)
		return;

	int tempRot = RotateNum;

	RotateNum = (RotateNum + 1) % 4;

	if (BlockCanMove(NowX, NowY))
	{
		EraseBlock();

		DrawBlock();
		return;
	}
	if (BlockCanMove(NowX + 1, NowY))
	{
		EraseBlock();
		NowX += 1;      
		DrawBlock();
		return;
	}
	if (BlockCanMove(NowX - 1, NowY))
	{
		EraseBlock();
		NowX -= 1;     
		DrawBlock();
		return;
	}
	if (BlockCanMove(NowX - 2, NowY) && BlockNum == 0)
	{
		EraseBlock();
		NowX -= 2;     
		DrawBlock();
		return;
	}
	RotateNum = tempRot;
}

// 블록을 아래로 움직이는 함수
BOOL DownMove()
{
	if (PlayerState == DEAD) return FAIL;


	if (BlockCanMove(NowX, NowY + 1))
	{
		EraseBlock();

		NowY++;

		DrawBlock();
		return SUCCESS;
	}

	else
	{
		UpdateBackGround();
	
		CheckFullLine();
	
		SendMessage(g_hWnd, WM_NewBlock, 0, 0);
		holdUsed = false;
		return FAIL;
	}
}

//배경의 배열을 업데이트하는 함수
void UpdateBackGround()
{
	int element;


	for (int row = 0; row < 4; row++) 
		for (int col = 0; col < 4; col++) 
		{
			element = Block[BlockNum][RotateNum][row][col];

			if (element)
				BackGround[NowY + row][NowX + col + 1] = element;
		}
}

//백스페이스 누를때마다 한줄씩 장애물이 올라오는지 체크
void Obstacle()
{
	int count = rand() % 4 + 5;  //5~8개의 랜덤 장애물 수
	int filled[10] = { 0 };      

	for (int i = 0; i < count;)
	{
		int x = rand() % 10;
		if (filled[x] == 0)
		{
			filled[x] = 1;
			i++;
		}
	}

	for(int row=0;row<19;row++)
		for (int col = 1; col <= 10; col++)
		{
			BackGround[row][col] = BackGround[row + 1][col];
		}
	for (int col = 1; col <= 10; col++)
	{
		BackGround[19][col] = filled[col - 1];
	}
}

//배경 지우기 함수
void EraseBackGround()
{
	HDC hDC = GetDC(g_hWnd);
	HPEN hPen, hOldPen;
	HBRUSH hBrush, hOldBrush;
	int x, y;


	hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));

	hBrush = CreateSolidBrush(RGB(0, 0, 0));

	hOldPen = (HPEN)SelectObject(hDC, hPen);

	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);


	for (int row = 0; row < 21; row++) 
		for (int col = 0; col < 12; col++)
			{
				x = 90 + col * 20;	
				y = row * 20;
		
				Rectangle(hDC, x, y, x + 20, y + 20);
			}

	SelectObject(hDC, hOldPen);
	SelectObject(hDC, hOldBrush);

	DeleteObject(hPen);
	DeleteObject(hBrush);

	ReleaseDC(g_hWnd, hDC);
}

//홀드 블록 함수
int HoldBlock()
{
	int temp = 0;
	if (PlayerState == DEAD || holdUsed) return FAIL;

	EraseBlock();

	if (Holdblock == -1)
	{
		Holdblock = BlockNum;
		BlockNum = NextBlockNum;
		NextBlockNum = NextBlockNum2;
		NextBlockNum2 = rand() % 7;

	}
	else {
		temp = BlockNum;
		BlockNum = Holdblock;
		Holdblock = temp;
	}
	holdUsed = TRUE;

	RotateNum = 0;
	NowX = 4;
	NowY = 0;

	DrawBlock();
	DrawNextBlock();
	return TRUE;
}

// 블록의 한 줄이 꽉 찼는지를 체크하는 함수
void CheckFullLine()
{
	int row, col, line;

	int elementNum;


	for (row = 19; row >= 0; row--)
	{
		elementNum = 0;
		
		for (col = 1; col <= 10; col++)
			elementNum += BackGround[row][col];

		
		if (elementNum == 10)
		{
			for (line = row; line > 0; line--)
				for (col = 1; col <= 10; col++)
					BackGround[line][col] = BackGround[line - 1][col];


			EraseFullLine(row);
			
			Score_num += 100;
			Line_num += 1;
			if (Score_num % 1000 == 0)
				Level_num++;

			row++;
		}
	}
}

// 블록이 가득찬 라인을 삭제하는 함수.
void EraseFullLine(int row)
{
	HDC hDC, hMemDC;
	HBITMAP hBmp;

	int Xlen = 200;

	int Ylen = row * 20;

	hDC = GetDC(g_hWnd);
	hMemDC = CreateCompatibleDC(hDC);
	hBmp = CreateCompatibleBitmap(hDC, 1000, 800);
	SelectObject(hMemDC, hBmp);

	BitBlt(hMemDC, 0, 0, Xlen, Ylen, hDC, 110, 0, SRCCOPY);
	BitBlt(hDC, 110, 20, Xlen, Ylen, hMemDC, 0, 0, SRCCOPY);

	DeleteDC(hMemDC);
	ReleaseDC(g_hWnd, hDC);
	DeleteObject(hBmp);
}