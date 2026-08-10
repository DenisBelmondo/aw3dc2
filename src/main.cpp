#include <array>
#include <cmath>
#include <iostream>
#include <optional>
#include <raylib.h>
#include <raymath.h>
#include <vector>

enum class ThingKind {
	player,
};

struct Thing {
	Vector2 position;
	float angle;
	ThingKind kind;
};

struct World {
	const std::vector<int> *map;
	size_t mapWidth;
	std::vector<Thing> things;
	std::optional<int> player;

	template <typename T>
	int wallAt(T x, T y) {
		return (*map)[int(y) * mapWidth + int(x)];
	}
};

Vector2 vector2FromAngle(float angle) {
	return { std::cos(angle), std::sin(angle) };
}

Vector3 unflatten(Vector2 v) {
	return { v.x, 0, v.y };
}

void spawn(World *world, ThingKind kind, Vector2 position = {}, float angle = 0) {
	world->things.push_back(Thing {
		.position = position,
		.angle = angle,
		.kind = kind,
	});
}

void startWorld(World *world) {
	for (size_t i = 0; i < world->things.size(); i++) {
		const auto &thing = world->things[i];

		switch (thing.kind) {
			case ThingKind::player:
				world->player = i;
				break;
		}
	}
}

void tickWorld(World *world, float dt) {
	float lookAxis = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT);
	float forwardAxis = IsKeyDown(KEY_W) - IsKeyDown(KEY_S);
	float strafeAxis = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);

	for (size_t i = 0; i < world->things.size(); i++) {
		if (world->things[i].kind == ThingKind::player) {
			world->player = i;
		}
	}

	if (world->player.has_value()) {
		Thing &player = world->things[world->player.value()];

		player.angle += lookAxis * 5 * dt;

		Vector2 playerDirection = vector2FromAngle(player.angle);
		Vector2 move {};

		move = playerDirection * forwardAxis;
		move += Vector2 { -playerDirection.y, playerDirection.x } * strafeAxis;
		move = Vector2Normalize(move);
		move *= 10 * dt;

		Vector2 desiredPos = player.position + move;

		const float skin = 0.001f;
		const float radius = 0.25f;

		if (move.x != 0) {
			float edge = radius;

			if (move.x < 0) {
				edge *= -1;
			}

			edge += desiredPos.x;

			if (world->wallAt(edge, player.position.y - radius)
					|| world->wallAt(edge, player.position.y + radius)) {
				desiredPos.x = std::floor(player.position.x);

				if (move.x < 0) {
					desiredPos.x += radius + skin;
				} else {
					desiredPos.x += 1.0f - radius - skin;
				}
			}
		}

		if (move.y != 0) {
			float edge = radius;

			if (move.y < 0) {
				edge *= -1;
			}

			edge += desiredPos.y;

			if (world->wallAt(player.position.x - radius, edge)
					|| world->wallAt(player.position.x + radius, edge)) {
				desiredPos.y = std::floor(player.position.y);

				if (move.y < 0) {
					desiredPos.y += radius + skin;
				} else {
					desiredPos.y += 1.0f - radius - skin;
				}
			}
		}

		player.position = desiredPos;
	}
}

const std::array mapValueToColor {
	Color {},
	RED,
	BLUE,
};

const size_t map1Width = 10;

const std::vector<int> map1 {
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

int main() {
	World world {};

	world.map = &map1;
	world.mapWidth = map1Width;

	spawn(&world, ThingKind::player, { 5, 5 });
	startWorld(&world);

	Camera3D camera {};

	camera.up = { 0, 1, 0 };
	camera.fovy = 73.7f;
	camera.projection = CameraProjection::CAMERA_PERSPECTIVE;

	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(640, 480, "A Wolfenstein 3D Clone");

	while (!WindowShouldClose()) {
		tickWorld(&world, GetFrameTime());

		if (world.player.has_value()) {
			Thing &player = world.things[world.player.value()];
			Vector2 playerDir = vector2FromAngle(player.angle);

			camera.position = unflatten(player.position);
			camera.target = camera.position + unflatten(playerDir);
		}

		BeginDrawing();
		ClearBackground(BLACK);

		auto worldMapSize = world.map->size();

		BeginMode3D(camera);

		for (size_t i = 0; i < worldMapSize; i++) {
			size_t value = size_t((*world.map)[i]);

			if (value == 0 || value >= mapValueToColor.size()) {
				continue;
			}

			size_t column = i % world.mapWidth;
			size_t row = i / world.mapWidth;

			DrawCube(
				unflatten({ float(column) + 0.5f, float(row) + 0.5f }),
				1, 1, 1,
				mapValueToColor[value]);
		}

		EndMode3D();

		EndDrawing();
	}

	CloseWindow();

	return 0;
}
