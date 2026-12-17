#include "raylib.h"
#include "raymath.h"

#include <utility>
#include <vector>
#include <tuple>

using namespace std;

class Snake
{
public:

#define TILE_SIZE 100

	int maxRow = 14;
	int maxCol = 7;

	bool AImode = false;

	const int screenWidth = maxRow * TILE_SIZE;
	const int screenHeight = maxCol*TILE_SIZE;

	Vector2 randomPositionVector()
	{
		return Vector2{(float)GetRandomValue(0, maxRow - 1), (float)GetRandomValue(0, maxCol -1)};
	}


	float rot;

	float countdown = 0.0f;

	struct Piece
	{
		Vector2 position; // top left
		Vector2 size = Vector2 { TILE_SIZE, TILE_SIZE };
		Color color = WHITE;
		float type = 0.0f;
		float rotation = 0.0f;
		Piece* parent;
		double gCost = 999;
		double hCost = 999;
		double fCost = 999;

		Texture2D snakeBody = LoadTexture("Snake.png");

		double GetSum()
		{
			return gCost + hCost + fCost;
		}

		void Draw ()
		{
			Rectangle source = Rectangle{ type * 4,0,4,4 };
			Rectangle destination = Rectangle{ position.x, position.y, size.x, size.y};
			destination.x *= TILE_SIZE;
			destination.y *= TILE_SIZE;
			destination.x += size.x / 2;
			destination.y += size.y / 2;

			DrawTexturePro(snakeBody, source, destination, Vector2{ size.x/2, size.y/2 }, rotation, color);
		}
	};

	vector<Piece*> pathfindingPath;
	vector<Piece> player;

	vector<vector<Piece>> grid;

	Piece* GetGridTileFromPos(Vector2 pos);

	Vector2 speed = Vector2 {0, 1};
	int frameCount = 0;
	
	Piece fruit;
	Texture2D fruitTexture;
	Texture2D gridBackground;


	bool inputEnabled = true;
	int freeze = 0;

	void Main(); // the Raylib stuff
	void Start(); // where starting stuff goes
	void Update(); // frame by frame calculation
	void DeathCollider();
	void Restart();
	void Reset();
	bool isValid(Vector2 pos);
	bool isUnblocked(Piece pathTile);
	bool isDestination(Vector2 pos);
	void tracePath(Piece* pathTile);
	double calculateHValue(Piece pathTile);
	bool calculate(Piece* newPiece, Piece* initialPiece, vector<Piece*>& closedList, vector<Piece*>& openList);
	void aStarSearch();
};