#include "ProjectEX.h"

Chunk::Chunk(double x_,double z_){
    x = x_;
    z = z_;

    X_Max = x+3.5;
    Z_Max = z+3.5;

    depth = -1;
}

void Chunk::Draw(){
    glPushMatrix();
    glTranslated(this->x,0,this->z);
    
    for(int i = 0;i<7;i++){
        glBegin(GL_QUADS);
        for(int j = 0;j<7;j++){
        
        glColor3f(0.5,0.5,0.5);
        glVertex3d(0.5*i,heights[i][j],0.5*j);
        glVertex3d(0.5*(i+1),heights[i+1][j],0.5*j);
        glVertex3d(0.5*(i+1),heights[i+1][j+1],0.5*(j+1));
        glVertex3d(0.5*i,heights[i][j+1],0.5*(j+1));
        
        }
        glEnd();
    }
    glPopMatrix();
}

void Chunk::addEdge(Chunk* pt,char direction){
      switch(direction){
         case 's':
         south = pt;
         break;
         case 'n':
         north = pt;
         break;
         case 'e':
         east = pt;
         break;
         case 'w':
         west = pt;
         break;
      }
   }






ChunkMap::ChunkMap(int width){
    this->width = width;
    this->PopulateChunks();
}

ChunkMap::~ChunkMap(){
    int size = chunks.size();
    for(int i = 0;i<size; i++){
        delete chunks[i];
    }
}

void ChunkMap::PopulateChunks(){
   Chunk* arr[width][width];
   arr[0][0]= new Chunk(0,0);
   chunks.push_back(arr[0][0]);
   for(int i = 1;i<width;i++){
      arr[i][0] = new Chunk(arr[i-1][0]->X_Max,0);
      chunks.push_back(arr[i][0]);
   }

   for(int j = 1;j<width;j++){
      arr[0][j] = new Chunk(0,arr[0][j-1]->Z_Max);
      chunks.push_back(arr[0][j]);
   }

   for(int i = 0;i<width;i++){
      for(int j = 1;j<width;j++){
         arr[i][j] = new Chunk(arr[i][j-1]->x,arr[i][j-1]->Z_Max);
         chunks.push_back(arr[i][j]);
      }
   }
}

void ChunkMap::Draw(){
   int size = chunks.size();
   for(int i = 0;i<size;i++){
      chunks[i]->Draw();
   }
}



