#include "ProjectEX.h"


Player::Player() {
	ph = 90;
	th = 0;

	lx = 0;
	ly = 0;
	lz = 0;

	x = lx - 2 * 500 * Sin(th) * Cos(ph);
	y = ly + 2 * 500 * Sin(ph);
	z = lz + 2 * 500 * Cos(th) * Cos(ph);
}

void Player::PlayerLookat(int dim) {
	x = lx - 2 * dim * Sin(th) * Cos(ph);
	y = ly + 2 * dim * Sin(ph);
	z = lz + 2 * dim * Cos(th) * Cos(ph);
	gluLookAt(x, y, z, lx, ly, lz, 0, 1, 0);
}
void Player::PlayerMove(char direction) {
	switch (direction) {
	case 'u':

		break;
	case 'd':

		break;
	case 'l':

		break;
	case 'r':

		break;
	case 'f':

		break;
	case 'b':

		break;
	default:
		return;
	}

}

void Player::PlayerRotate(char direction, double magnitude) {
	switch (direction) {
	case 'u':
		ph += magnitude;
		break;
	case 'd':
		ph -= magnitude;

		break;
	case 'l':
		th -= magnitude;
		break;
	case 'r':
		th += magnitude;
		break;
	default:
		return;
	}

	th %= 360;
	ph %= 360;
}
