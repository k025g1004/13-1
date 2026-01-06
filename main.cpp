#include <Novice.h>
#include <cstring>
#include <cmath>
#include <vector>

const char kWindowTitle[] = "13-1";

struct Bullet {
	float x;
	float y;
	float vy;
	float radius;
	bool isAlive;
};

class Enemy {
public:
	float x;
	float y;
	float vx;
	float radius;
	bool isAlive;
	static bool allDead;

	Enemy(float x_, float y_, float vx_) {
		x = x_;
		y = y_;
		vx = vx_;
		radius = 20.0f;
		isAlive = true;
	}

	void Update(std::vector<Bullet>& bullets) {
		if (allDead) {
			isAlive = false;
			return;
		}

		x += vx;

		if (x - radius < 0 || x + radius > 1280) {
			vx *= -1.0f;
		}

		for (Bullet& bullet : bullets) {
			if (!bullet.isAlive) continue;

			float dx = x - bullet.x;
			float dy = y - bullet.y;
			float dist = dx * dx + dy * dy;
			float r = radius + bullet.radius;

			if (dist <= r * r) {
				allDead = true;
				bullet.isAlive = false;
				break;
			}
		}
	}

	void Draw() {
		if (isAlive && !allDead) {
			Novice::DrawEllipse(
				(int)x, (int)y,
				(int)radius, (int)radius,
				0.0f, RED, kFillModeSolid
			);
		}
	}

	static void Reset() {
		allDead = false;
	}
};

bool Enemy::allDead = false;

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	Novice::Initialize(kWindowTitle, 1280, 720);

	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	float playerX = 640.0f;
	float playerY = 600.0f;
	float playerSpeed = 8.0f;

	std::vector<Bullet> bullets;

	Enemy enemyA(300.0f, 300.0f, 6.0f);
	Enemy enemyB(900.0f, 400.0f, -7.0f);

	while (Novice::ProcessMessage() == 0) {
		Novice::BeginFrame();

		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		if (keys[DIK_A]) playerX -= playerSpeed;
		if (keys[DIK_D]) playerX += playerSpeed;
		if (keys[DIK_W]) playerY -= playerSpeed;
		if (keys[DIK_S]) playerY += playerSpeed;

		if (preKeys[DIK_SPACE] == 0 && keys[DIK_SPACE]) {
			Bullet bullet{};
			bullet.x = playerX;
			bullet.y = playerY;
			bullet.vy = -12.0f;
			bullet.radius = 20.0f;
			bullet.isAlive = true;
			bullets.push_back(bullet);
		}

		for (Bullet& bullet : bullets) {
			if (!bullet.isAlive) continue;

			bullet.y += bullet.vy;
			if (bullet.y + bullet.radius < 0) {
				bullet.isAlive = false;
			}
		}

		enemyA.Update(bullets);
		enemyB.Update(bullets);

		if (preKeys[DIK_R] == 0 && keys[DIK_R]) {
			Enemy::Reset();
			enemyA.isAlive = true;
			enemyB.isAlive = true;
			bullets.clear();
		}

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		Novice::DrawEllipse(
			(int)playerX, (int)playerY,
			30, 30, 0.0f, GREEN, kFillModeSolid
		);

		for (Bullet& bullet : bullets) {
			if (!bullet.isAlive) continue;

			Novice::DrawEllipse(
				(int)bullet.x, (int)bullet.y,
				(int)bullet.radius, (int)bullet.radius,
				0.0f, WHITE, kFillModeSolid
			);
		}

		enemyA.Draw();
		enemyB.Draw();

		Novice::ScreenPrintf(10, 10, "enemyA isAlive : %d", enemyA.isAlive);
		Novice::ScreenPrintf(10, 30, "enemyB isAlive : %d", enemyB.isAlive);
		Novice::ScreenPrintf(10, 50, "WASD : player Move");
		Novice::ScreenPrintf(10, 70, "shot : SPACE");
		Novice::ScreenPrintf(10, 90, "enemy respawn : R");

		///
		/// ↑描画処理ここまで
		///

		Novice::EndFrame();

		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	Novice::Finalize();
	return 0;
}
