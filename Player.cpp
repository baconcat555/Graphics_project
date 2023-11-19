#include "ProjectEX.h"


Player::Player(int width) {
	ph = 0;
	th = 0;

	Ex = (width*3.5)/2;
	Ez = (width*3.5)/2;
	Ey = 10;

	cam_front_x = 0;
	cam_front_y = 0;
	cam_front_z = 0.5;
}

void Player::PlayerLookat() {
	gluLookAt(Ex,Ey,Ez , Ex+cam_front_x,Ey+cam_front_y,Ez+cam_front_z , 0,Cos(ph),0);
}
void Player::PlayerMove(char direction) {
	switch (direction) {
	case 'u':

		break;
	case 'd':

		break;
	case 'l':
		th+=3;
		cam_front_x = Sin(th);
		cam_front_z = Cos(th);
		break;
	case 'r':
	    th-=3;
        cam_front_x = Sin(th);
        cam_front_z = Cos(th);
		break;
	case 'f':
		Ex+=cam_front_x;
		Ez+=cam_front_z;
		break;
	case 'b':
	    Ex-=cam_front_x;
        Ez-=cam_front_z;
		break;
	default:
		return;
	}

}
/*
   if(key== GLUT_KEY_DOWN){
      ph -= 1;
      cam_front_y = Sin(ph);

   }
   if(key== GLUT_KEY_UP){
      ph += 1;
      cam_front_y  =Sin(ph);

   }
*/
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
	if(ph<=-90){

	}else{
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
