#ifndef ProjectEX
#define ProjectEX

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>
#include <vector>
#include <string>

// GLEW _MUST_ be included first
#ifdef USEGLEW
#include <GL/glew.h>
#endif
//  Get all GL prototypes
#define GL_GLEXT_PROTOTYPES
//  Select SDL, SDL2, GLFW or GLUT
#if defined(SDL2)
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#elif defined(SDL)
#include <SDL/SDL.h>
#include <SDL/SDL_mixer.h>
#elif defined(GLFW)
#include <GLFW/glfw3.h>
#elif defined(__APPLE__)
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
//  Make sure GLU and GL are included
#ifdef __APPLE__
#include <OpenGL/glu.h>
#include <OpenGL/gl.h>
// Tell Xcode IDE to not gripe about OpenGL deprecation
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#else
#include <GL/glu.h>
#include <GL/gl.h>
#endif

//  cos and sin in degrees
#define Cos(th) cos(3.14159265/180*(th))
#define Sin(th) sin(3.14159265/180*(th))

#ifdef __cplusplus
extern "C" {
#endif
	//c files go here

}

#ifdef __cplusplus
	struct Color{
		double r,g,b;
	};
		

	struct XYpoint{
		double x,z;
	};
	struct XYZpoint{
		double x,y,z;
	};
	struct Biome{
		char name;
		Color BiomeColor;
		double dist_to_ctr;
		double dist_to_ctr2;
		std::vector<double> distances;
	};
	struct BiomePt{
		Biome biome_;
		XYpoint position;
	};
	struct NW_Vec{
		double xpart;
		double ypart;
		double zpart;
	};
	struct Obj{
		int x_idx;
		int z_idx;
		int obj;
		char name;
		char biomename;
		double scale;
		int rotate = 0;
		int rotate2 = 0;
		double color[3];
	};


	class Player{

public:
	double Ex;
	double Ez;
	double Ey;

	double cam_front_x;
	double cam_front_y;
	double cam_front_z;

	//angle in degrees
	int ph;
	int th;
	Player(int width);
	void PlayerLookat();
	void PlayerMove(char direction,double dt);
	void PlayerRotate(char direction, double dt);
};
class Chunk{
	public:
	double x,z;
	double X_Max;
	double Z_Max;
	double X_Min;
	double Z_Min;
	double sideLengths = 4;
	int depth;
	
	Biome biomes[8][8];
	double heights[8][8];
	NW_Vec normals[8][8];

	std::vector<Obj> objects;

	Chunk(double x_,double z_);
	void Draw(char type,unsigned int* textures);
	void GenObjs();
	void Zero();
};

class ChunkMap{
	public:
	std::vector<BiomePt*> BiomeDeter;
	std::vector<Biome*> allBiomes;
	std::vector<Obj> allObjects;
	int renderDistance;
	int width;
	double sideLengths = 4;
	Chunk*** ChunkArr;
	unsigned int texture[7];
	unsigned int water_texture;

	ChunkMap(int width_,int renderDistance_,int seed);

	~ChunkMap();
	void PopulateChunks();
	void PopulateHeights();
	void PopulateBiomes();
	void PopulateNormals();
	double getHeight(Chunk* chunk,double x,double z);
	void AddTexture(unsigned int name,int index);
	void AddObject(int obj,char name,char biom,double scale_,double* color);
	void fixEdges();
	void smooth();
	double Draw(double x,double z);

	
};



#endif
	//player functions




#endif