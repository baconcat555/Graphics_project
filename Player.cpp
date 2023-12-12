#include "ProjectEX.h"


Player::Player(int width) {
	ph = 0;
	th = 0;

	Ex = (width*3.5)/2;
	Ez = (width*3.5)/2;
	Ey = 25;

	cam_front_x = 0;
	cam_front_y = 0;
	cam_front_z = 0.5;
}

void Player::PlayerLookat() {
	gluLookAt(Ex,Ey,Ez , Ex+Sin(th),Ey+Sin(ph),Ez+Cos(th) , 0,Sin(ph+90),0);
}
void Player::PlayerMove(char direction,double dt) {
	switch (direction) {
	case 'u':
		Ey+=5;
		break;
	case 'd':

		break;
	case 'l':
		th+=3;
		break;
	case 'r':
	    th-=3;
		break;
	case 'f':
		Ex+=8*cam_front_x*20/dt;
		Ez+=8*cam_front_z*20/dt;
		break;
	case 'b':
	    Ex-=2*cam_front_x*20/dt;
        Ez-=2*cam_front_z*20/dt;
		break;
	default:
		return;
	}
	cam_front_z = Cos(th);
	cam_front_x = Sin(th);
	th%=360;
	ph%=360;

}


void Player::PlayerRotate(char direction, double magnitude) {
	switch (direction) {
	case 'u':
	if(ph>=90){

	}else{
		ph += magnitude;
		cam_front_y = Sin(ph);
	}

		break;
	case 'd':
	if(ph>-90+magnitude){
		ph -= magnitude;
		cam_front_y =Sin(ph);
	}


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
