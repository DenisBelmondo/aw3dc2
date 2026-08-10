#include <raylib.h>
#include <raymath.h>

typedef struct world {
	const int *map;
	int mapPitch;
	Vector2 playerPosition;
	float playerAngle;
} World;

constexpr int map[] = {
	1,1,1,1,1,1,1,1,1,1,
	1,0,0,0,0,0,0,2,2,1,
	1,0,0,0,0,0,0,0,2,1,
	1,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,1,
	1,1,1,1,1,1,1,1,1,1,
};

constexpr int mapPitch = 10;
constexpr float lookSpeed = 5;
constexpr float moveSpeed = 10;

constexpr Color colorMap[] = {
	(Color){0},
	RED,
	BLUE,
};

static void dda(int **grid, float x1, float y1, float x2, float y2, bool(*visit)(int value, int x, int y)) {
	int cellX = x1;
	int cellY = y1;
	float rayDirX = x2 - x1;
	float rayDirY = y2 - y1;
	float sideX = 0;
	float sideY = 0;
	float stepX = 0;
	float stepY = 0;

	if (rayDirX > 0) {
		sideX = ceilf(x1) - x1;
		stepX = 1;
	} else if (rayDirX < 0) {
		sideX = floorf(x1) - x1;
		stepX = -1;
	}

	if (rayDirY > 0) {
		sideY = ceilf(y1) - y1;
		stepY = 1;
	} else if (rayDirY < 0) {
		sideY = floorf(y1) - y1;
		stepY = -1;
	}

	float dx = fabsf(1 / rayDirX);
	float dy = fabsf(1 / rayDirY);

	while (!visit(grid[cellX][cellY], cellX, cellY)) {
		if (sideX > sideY) {
			sideX += dx;
			cellX += stepX;
		} else {
			sideY += dy;
			cellY += stepY;
		}
	}
}

static Vector2 v2FromAngle(float angle) {
	return (Vector2){ cosf(angle), -sinf(angle) };
}

static Vector2 v2Right(Vector2 v) {
	return (Vector2){ v.y, -v.x };
}

static Vector3 unflatten(Vector2 v) {
	return (Vector3){ v.x, 0, -v.y };
}

static int mapAt(const World *world, int x, int y) {
	return world->map[y * world->mapPitch + x];
}

static void tickWorld(World *world, float dt) {
	float forwardAxis = IsKeyDown(KEY_W) - IsKeyDown(KEY_S);
	float strafeAxis = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);
	float lookAxis = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT);

	world->playerAngle += lookAxis * lookSpeed * dt;

	Vector2 playerDir = v2FromAngle(world->playerAngle);
	Vector2 forwardMove = Vector2Scale(playerDir, forwardAxis);
	Vector2 strafeMove = Vector2Scale(v2Right(playerDir), strafeAxis);
	Vector2 heading = Vector2Normalize(Vector2Add(forwardMove, strafeMove));
	Vector2 move = Vector2Scale(heading, moveSpeed * dt);

	Vector2 current = world->playerPosition;
	Vector2 desired = Vector2Add(current, move);

	int currentX = floorf(current.x);
	int currentY = floorf(current.y);
	int desiredX = floorf(desired.x);
	int desiredY = floorf(desired.y);

	if (mapAt(world, desiredX, currentY)) {
		desired.x = current.x;
	}

	if (mapAt(world, currentX, desiredY)) {
		desired.y = current.y;
	}

	world->playerPosition = desired;
}

static void drawWorld(const World *world, Camera3D *camera) {
	Vector2 playerDir = v2FromAngle(world->playerAngle);

	camera->position = unflatten(world->playerPosition);
	camera->target = Vector3Add(camera->position, unflatten(playerDir));

	BeginDrawing();
	ClearBackground(BLACK);
	BeginMode3D(*camera);

	for (int i = 0; i < world->mapPitch * world->mapPitch; i++) {
		int x = i % world->mapPitch;
		int y = i / world->mapPitch;
		int tile = world->map[i];

		if (tile) {
			DrawCube(unflatten((Vector2){ x + 0.5f, y + 0.5f }), 1, 1, 1, colorMap[tile]);
		}
	}

	EndMode3D();
	EndDrawing();
}

int main(void) {
	World world = {
		.map = map,
		.mapPitch = mapPitch,
		.playerPosition = { 5, 5 },
	};

	Camera3D camera = {
		.fovy = 90,
		.projection = CAMERA_PERSPECTIVE,
		.up = { 0, 1, 0 },
	};

	InitWindow(640, 480, "Fight Fight Danger");

	while (!WindowShouldClose()) {
		tickWorld(&world, GetFrameTime());
		drawWorld(&world, &camera);
	}

	CloseWindow();

	return 0;
}
