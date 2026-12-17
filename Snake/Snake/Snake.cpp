#include "Snake.h"
#include "raylib.h"
#include <iostream>
#include <stack>
#include <algorithm>

void Snake::Main()
{
	InitWindow(screenWidth, screenHeight, "Snake Game");
	Start();
	SetTargetFPS(60);
	Rectangle source = Rectangle{ 0,0,28,16 };
	Rectangle destination = Rectangle{ 0,0,(float)screenWidth,(float)screenHeight };

	aStarSearch();

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground({ 25,16,28,255 });

		Update();

		EndDrawing();
	}

	CloseWindow();
}
void Snake::Restart()
{
	AImode = false;
	grid.clear();
	for (int i = 0; i < maxRow; i++)
	{
		vector<Piece> columnRows;
		for (int j = 0; j < maxCol; j++)
		{
			Piece piece;
			piece.position = { (float)i, (float)j };
			piece.type = 5;
			columnRows.push_back(piece);
		}
		grid.push_back(columnRows);
	}


	Piece* pos = GetGridTileFromPos(randomPositionVector());

	pos->type = 10;
	
	for (int i = 0; i < 3; i++)
	{
		//up/down
		if (GetGridTileFromPos(pos->position - Vector2{ (float)i,0 }) != nullptr)
		{
			GetGridTileFromPos(pos->position - Vector2{ (float)i,0 })->type = 9 - i;
		}
		if (GetGridTileFromPos(pos->position + Vector2{ (float)i,0 }) != nullptr)
		{
			GetGridTileFromPos(pos->position + Vector2{ (float)i,0 })->type = 9 - i;
		}
		//left/right
		if (GetGridTileFromPos(pos->position - Vector2{ 0,(float)i }) != nullptr)
		{
			GetGridTileFromPos(pos->position - Vector2{ 0,(float)i })->type = 9 - i;
		}
		if (GetGridTileFromPos(pos->position + Vector2{ 0,(float)i }) != nullptr)
		{
			GetGridTileFromPos(pos->position + Vector2{ 0,(float)i })->type = 9 - i;
		}

		//diagonal right up
		if (GetGridTileFromPos(pos->position + Vector2{ (float)i,(float)i }) != nullptr)
		{
			GetGridTileFromPos(pos->position + Vector2{ (float)i,(float)i })->type = 9 - i;
		}

		//diagonal left down
		if (GetGridTileFromPos(pos->position - Vector2{ (float)i,(float)i }) != nullptr)
		{
			GetGridTileFromPos(pos->position - Vector2{ (float)i,(float)i })->type = 9 - i;
		}

		//diagonal left up
		if (GetGridTileFromPos(pos->position + Vector2{ -(float)i,(float)i }) != nullptr)
		{
			GetGridTileFromPos(pos->position + Vector2{ -(float)i,(float)i })->type = 9 - i;
		}

		//diagonal right down
		if (GetGridTileFromPos(pos->position + Vector2{ (float)i,-(float)i }) != nullptr)
		{
			GetGridTileFromPos(pos->position + Vector2{ (float)i,-(float)i })->type = 9 - i;
		}
	}
	
	Reset();

	player.clear();
	Piece head;

	Vector2 randomPosition = randomPositionVector();

	head.position = randomPosition;
	player.push_back(head);

	fruit.position = randomPosition;

	while (fruit.position == randomPosition)
	{
		fruit.position = randomPositionVector();
	}
	fruit.type = 3;
	aStarSearch();
}
void Snake::DeathCollider()
{
	for (int i = 0; i < player.size(); i++)
	{
		if (i != 0)
		{
			if (player[0].position == player[i].position)
			{
				freeze = 100;
			}
		}
	}

	if (player[0].position.x > maxRow - 1 || player[0].position.x < 0)
		freeze = 100;
	if (player[0].position.y > maxCol - 1 || player[0].position.y < 0)
		freeze = 100;
}
void Snake::Start() 
{
	rot = 270;
	fruit.snakeBody = LoadTexture("Snake.png");
	Restart();
}
void Snake::Update() 
{ 
	if (AImode)
	{
		countdown -= GetFrameTime();
		if (countdown <= 0.0f)
		{
			countdown = 0.0f;
			AImode = false;
			for (int i = player.size() - 1; i >= 0; i--)
			{
				player[i].snakeBody = LoadTexture("Snake.png");
			}
			for (int i = 0; i < maxRow; i++)
			{
				for (int j = 0; j < maxCol; j++)
				{
					grid[i][j].snakeBody = LoadTexture("Snake.png");
				}
			}
		}
	}

	frameCount ++;

	for (int i = 0; i < maxRow; i++)
	{
		for (int j = 0; j < maxCol; j++)
		{
			grid[i][j].Draw();
		}
	}

	if (freeze > 0)
	{
		freeze--;
		for (Piece p : player)
		{
			p.color = RED;
			p.Draw();
		}

		fruit.Draw();

		if (freeze <= 0)
		{
			Restart();
		}
		return;
	}
	
	if (inputEnabled)
	{
		if (AImode)
		{
			inputEnabled = false;
			if (pathfindingPath.size() >= 2)
			{
				speed = pathfindingPath[1]->position - player[0].position;
			}
		}
		else
		{
			if (IsKeyPressed((KEY_DOWN)) && speed.y == 0)
			{
				speed = Vector2{ 0, 1 };
				inputEnabled = false;
			}
			else if (IsKeyPressed((KEY_UP)) && speed.y == 0)
			{
				speed = Vector2{ 0, -1 };
				inputEnabled = false;
			}
			else if (IsKeyPressed((KEY_RIGHT)) && speed.x == 0)
			{
				speed = Vector2{ 1, 0 };
				inputEnabled = false;
			}
			else if (IsKeyPressed((KEY_LEFT)) && speed.x == 0)
			{
				speed = Vector2{ -1, 0 };
				inputEnabled = false;
			}
		}
	}
	
	if (speed == Vector2{ 1, 0 })
	{
		rot = 180;
	}
	if (speed == Vector2{ 0, 1 })
	{
		rot = 270;
	}
	if (speed == Vector2{ -1, 0 })
	{
		rot = 0;
	}
	if (speed == Vector2{ 0, -1 })
	{
		rot = 90;
	}

	if (frameCount % 20 == 0)
	{
		inputEnabled = true;
		for (int i = player.size() -1; i > 0; i--)
		{
			player[i].position = player[i - 1].position;
			player[i].rotation = player[i - 1].rotation;
		}

		player[0].position += speed;

		DeathCollider();

		if (freeze == 100)
			player[0].position -= speed;

		if (player[0].position == fruit.position) // ran into a fruit
		{
			if (fruit.type == 6)
			{
				fruit.type = 3;
				AImode = true;
				countdown += 10.0f;

				for (int i = player.size() - 1; i >= 0; i--)
				{
					player[i].snakeBody = LoadTexture("Snake2.png");
				}
				for (int i = 0; i < maxRow; i++)
				{
					for (int j = 0; j < maxCol; j++)
					{
						grid[i][j].snakeBody = LoadTexture("Snake2.png");
					}
				}
			}
			Piece tail;
			if (AImode)
			{
				tail.snakeBody = LoadTexture("Snake2.png");
			}
			tail.type = 1;
			tail.position = player[player.size() - 1].position;
			if (player.size() > 1) player[player.size() - 1].type = 1;
			player.push_back(tail);

			bool occupied = true;

			while (occupied)
			{
				fruit.position = randomPositionVector();
				occupied = false;
				for (int i = 0; i < player.size(); i++)
				{
					if (fruit.position == player[i].position)
					{
						occupied = true;
					}
				}
			}
			if (GetRandomValue(0, 4) == 1)
			{
				fruit.type = 6;
			}
		}
		aStarSearch();
	}
	
	if (pathfindingPath.size() != 0)
	{
		for (int a = 0; a < pathfindingPath.size(); a++)
		{
			Piece pathfindingNode = *pathfindingPath[a];
			pathfindingNode.type = 4;
			pathfindingNode.Draw();
		}
	}

	for (int i = player.size() - 1; i >= 0; i--)
	{
		if (i == 0)
		{
			player[i].rotation = rot;
		}
		if (player.size() > 1 && i == player.size() - 1)
		{ 
			player[i].type = 2;
		}
		player[i].Draw();
	}

	fruit.Draw();

	if (AImode)
	{
		int fontSize = 280;

		const char* text = TextFormat("%.1f", countdown);

		int textWidth = MeasureText(text, fontSize);
		DrawText(text, (GetScreenWidth() - textWidth) / 2, (GetScreenHeight() - fontSize) / 2, fontSize, WHITE);
	}

}

bool Snake::isValid(Vector2 pos)
{
    return (pos.x >= 0) && (pos.x < maxRow) && (pos.y >= 0) && (pos.y < maxCol);
}

void Snake::Reset()
{
    for (int i = 0; i < maxRow; i++)
    {
        for (int j = 0; j < maxCol; j++)
        {
            grid[i][j].parent = nullptr;
            grid[i][j].gCost = grid[i][j].type == 6 ? 1 : grid[i][j].type == 8 ? 3 : grid[i][j].type == 9 ? 4 : 5;
            grid[i][j].hCost = 1;
            grid[i][j].fCost = 1;

        }
    }
}
Snake::Piece* Snake::GetGridTileFromPos(Vector2 pos)
{
	if (!isValid(pos)) return nullptr;
	return &grid[pos.x][pos.y];
}
bool Snake::isUnblocked(Piece pathTile)
{
    for (int i = 0; i < player.size(); i++)
    {
        if (player[i].position == pathTile.position)
        {
            return false;
        }
    }
    return true;
}
bool Snake::isDestination(Vector2 pos)
{
    return (pos == fruit.position);
}
double Snake::calculateHValue(Piece pathTile)
{
	return Vector2Distance(pathTile.position, fruit.position);
}
void Snake::tracePath(Piece* pathTile)
{
    stack<Piece*> Path;

    while (!(pathTile->parent->position == pathTile->position))
    {
        Path.push(pathTile);
        pathTile = pathTile->parent;
    }

    Path.push(pathTile);
    while (!Path.empty())
    {
        Piece* p = Path.top();
		p->Draw();
		pathfindingPath.push_back(p);
        Path.pop();
    }
}
bool Snake::calculate(Piece* newPiece, Piece* initialPiece, vector<Piece*>& closedList, vector<Piece*>& openList)
{
	if (isValid(newPiece->position) == true)
	{
		if (isDestination(newPiece->position) == true)
		{
			newPiece->parent = initialPiece;
			tracePath(newPiece);
			return true;
		}

		bool alreadyInList = false;
		for (int i = 0; i < closedList.size(); i++)
		{
			if (newPiece == closedList[i])
			{
				alreadyInList = true;
				break;
			}
		}

		if (alreadyInList || !isUnblocked(*newPiece)) return false;

		double tileCost =
			newPiece->type == 5 ? 1 :
			newPiece->type == 7 ? 2 :
			newPiece->type == 8 ? 4 :
			newPiece->type == 9 ? 6 : 8;

		double gNew = initialPiece->gCost + tileCost;
		double hNew = calculateHValue(*newPiece);
		double fNew = gNew + hNew;

		bool foundInOpen = false;

		for (int i = 0; i < openList.size(); i++)
		{
			if (newPiece == openList[i])
			{
				foundInOpen = true;
				break;
			}
		}

		if (!foundInOpen || gNew < newPiece->gCost)
		{
			newPiece->fCost = fNew;
			newPiece->gCost = gNew;
			newPiece->hCost = hNew;
			newPiece->parent = initialPiece;

			if (!foundInOpen)
				openList.push_back(newPiece);
		}
	}
	return false;
}

void Snake::aStarSearch()
{
	pathfindingPath.clear();
    if (isValid(player[0].position) == false)
    {
        return;
    }
    if (isValid(fruit.position) == false)
    {
        return;
    }
    if (isUnblocked(fruit) == false)
    {
        return;
    }
    if (isDestination(player[0].position) == true)
    {
        return;
    }
   
    Reset();

	Piece* startPos = GetGridTileFromPos(player[0].position);

	startPos->fCost = 0;
	startPos->hCost = 0;
	startPos->gCost = 0;
	startPos->parent = startPos;

    vector<Piece*> openList;
    vector<Piece*> closedList;

    openList.push_back(startPos);

    bool foundDest = false;

    while (!openList.empty())
    {
        Piece* p = openList[0];

        closedList.push_back(p);
        openList.erase(openList.begin());

		Piece* northPiece = GetGridTileFromPos(Vector2{ p->position.x - 1, p->position.y });

		if (northPiece != nullptr && calculate(northPiece, p, closedList, openList) == true)
		{
			foundDest = true;
			return;
		}

		Piece* southPiece = GetGridTileFromPos(Vector2{ p->position.x + 1, p->position.y });
		if (southPiece != nullptr && calculate(southPiece, p, closedList, openList) == true)
		{
			foundDest = true;
			return;
		}

		Piece* eastPiece = GetGridTileFromPos(Vector2{ p->position.x, p->position.y + 1 });
		if (eastPiece != nullptr && calculate(eastPiece, p, closedList, openList) == true)
		{
			foundDest = true;
			return;
		}

		Piece* westPiece = GetGridTileFromPos(Vector2{ p->position.x, p->position.y - 1 });
		if (westPiece != nullptr && calculate(westPiece, p, closedList, openList) == true)
		{
			foundDest = true;
			return;
		}

		auto Compare = [](Piece* a, Piece* b)
			{
				return a->GetSum() < b->GetSum();
			};

		std::sort(openList.begin(), openList.end(), Compare);
    }

	if (foundDest == false)
	{
		tracePath(closedList.back());
	}
}