
#include<stdlib.h>
#include "ProjectEX.h"
#include <iostream>
#include <algorithm>

using namespace std;
/*
 *  Draw vertex in polar coordinates with normal
 */
static void Vertex(double th,double ph)
{
   double x = Sin(th)*Cos(ph);
   double y = Cos(th)*Cos(ph);
   double z =         Sin(ph);
   //  For a sphere at the origin, the position
   //  and normal vectors are the same
   glNormal3d(x,y,z);
   glVertex3d(x,y,z);
}

/*
 *  Draw a ball
 *     at (x,y,z)
 *     radius (r)
 */
static void ball(double x,double y,double z,double r)
{
   //  Save transformation
   //  Offset, scale and rotate
   glPushMatrix();
   glTranslated(x,y,z);
   glScaled(r,r,r);
   //  Bands of latitude
   for (int ph=-90;ph<90;ph+=10)
   {
      glBegin(GL_QUAD_STRIP);
      for (int th=0;th<=360;th+=2*10)
      {
         Vertex(th,ph);
         Vertex(th,ph+10);
      }
      glEnd();
   }
   glPopMatrix();
   //  Undo transofrmations
}


NW_Vec crossUp(NW_Vec first, NW_Vec second){
   NW_Vec output;
   output.xpart = first.ypart*second.zpart-first.zpart*second.ypart;
   output.ypart = first.xpart*second.zpart-first.zpart*second.xpart;
   output.zpart = first.xpart*second.ypart-first.ypart*second.xpart;

   double combined = output.xpart*output.xpart+output.ypart*output.ypart+output.zpart*output.zpart;
   double length = sqrt(combined);

   output.xpart /= length;
   output.ypart /= length;
   output.zpart /= length;


   if(output.ypart>=0){
      return output;
   }else{
      output.xpart *=-1;
      output.zpart *=-1;
      output.ypart *=-1;

      return output;
   }

}




Color lerp(Color a, Color b, float t){
   Color c;
   c.r = (1-t)*a.r+t*b.r;
   c.g = (1-t)*a.g+t*b.g;
   c.b = (1-t)*a.b+t*b.b;

   return c;
}


Chunk::Chunk(double x_,double z_){


    x = x_;
    z = z_;

    X_Max = x+7*sideLengths;
    Z_Max = z+7*sideLengths;


}

void Chunk::Draw(){
    glPushMatrix();
    glTranslated(this->x,0,this->z);
    glColor3d(0,0,0);
    
    for(int i = 0;i<7;i++){
         glBegin(GL_QUADS);
         for(int j = 0;j<7;j++){

            glNormal3d(normals[i][j].xpart,normals[i][j].ypart,normals[i][j].zpart);
            glColor3d(biomes[i][j].BiomeColor.r,biomes[i][j].BiomeColor.g,biomes[i][j].BiomeColor.b);
            glVertex3d(sideLengths*i,heights[i][j],sideLengths*j);

            glNormal3d(normals[i+1][j].xpart,normals[i+1][j].ypart,normals[i+1][j].zpart);
            glColor3d(biomes[i+1][j].BiomeColor.r,biomes[i+1][j].BiomeColor.g,biomes[i+1][j].BiomeColor.b);
            glVertex3d(sideLengths*(i+1),heights[i+1][j],sideLengths*j);

            glNormal3d(normals[i+1][j+1].xpart,normals[i+1][j+1].ypart,normals[i+1][j+1].zpart);
            glColor3d(biomes[i+1][j+1].BiomeColor.r,biomes[i+1][j+1].BiomeColor.g,biomes[i+1][j+1].BiomeColor.b);
            glVertex3d(sideLengths*(i+1),heights[i+1][j+1],sideLengths*(j+1));

            glNormal3d(normals[i][j+1].xpart,normals[i][j+1].ypart,normals[i][j+1].zpart);
            glColor3d(biomes[i][j+1].BiomeColor.r,biomes[i][j+1].BiomeColor.g,biomes[i][j+1].BiomeColor.b);
            glVertex3d(sideLengths*i,heights[i][j+1],sideLengths*(j+1));

         }
         glEnd();
      glColor3d(1,1,1);
    }

   //    for(int i = 0;i<8;i++){


   //       glColor3d(1,1,1);
         
   //       for(int j = 0;j<8;j++){
   //          glBegin(GL_LINES);
   //          glVertex3d(sideLengths*i,heights[i][j],sideLengths*j);
   //          glVertex3d(sideLengths * i + 4*normals[i][j].xpart, heights[i][j] + 4*normals[i][j].ypart, sideLengths * j + 4*normals[i][j].zpart);
   //          glEnd();
   //       }
   //       glColor3d(1,1,1);
   //  }
    glPopMatrix();
}






ChunkMap::ChunkMap(int width_,int renderDistance_){
   
   //setting up all biomes
   Biome* temp = new Biome;
   temp->name = 'd';
   temp->BiomeColor.r = 0.99;
   temp->BiomeColor.g = 0.93;
   temp->BiomeColor.b = 0.73;
   allBiomes.push_back(temp);

   temp = new Biome;
   temp->name = 'p';
   temp->BiomeColor.r = 0.28;
   temp->BiomeColor.g = 0.4;
   temp->BiomeColor.b = 0.27;
   allBiomes.push_back(temp);

   temp = new Biome;
   temp->name = 'm';
   temp->BiomeColor.r = 0.28;
   temp->BiomeColor.g = 0.28;
   temp->BiomeColor.b = 0.28;
   allBiomes.push_back(temp);

   temp = new Biome;
   temp->name = 's';
   temp->BiomeColor.r = 0.25;
   temp->BiomeColor.g = 0.3;
   temp->BiomeColor.b = 0.12;
   allBiomes.push_back(temp);




   this->width = width_;



   this->renderDistance = renderDistance_;
   ChunkArr = new Chunk**[width];
   for(int i =0;i<width;i++){
      ChunkArr[i] = new Chunk*[width];
   }

}

void ChunkMap::PopulateBiomes(){
   int biomeVoronoi = 10;

      for(int i = 0;i<biomeVoronoi;i++){
      BiomePt* temp = new BiomePt;
      temp->position.x = rand()%((int)(width*sideLengths*7));
      temp->position.z = rand()%((int)(width*sideLengths*7));
      temp->biome_= *allBiomes[rand()%allBiomes.size()];
      BiomeDeter.push_back(temp);
   }


    for(int i = 0;i<width;i++){
      for(int j = 0;j<width;j++){
         for(int l = 0;l<8;l++){
            for(int k = 0;k<8;k++){
               double curX = ChunkArr[i][j]->x+sideLengths*k;
               double curZ = ChunkArr[i][j]->z+sideLengths*l;
               std::vector<double> distance;
               int size = BiomeDeter.size();
               for(int m = 0;m<size;m++){
                  double d = sqrt(pow((curX-BiomeDeter[m]->position.x),2)+pow((curZ-BiomeDeter[m]->position.z),2));
                  distance.push_back(d);
               }
               double secondDist = 0;
               int minDistidx = 0;
               double minDist = distance[0];
               for(int m = 0;m<size;m++){
                  if(distance[m]<minDist){
                     secondDist = minDist;
                     minDist = distance[m];
                     minDistidx = m;
                  }
               }
               ChunkArr[i][j]->biomes[k][l] = BiomeDeter[minDistidx]->biome_;
               sort(distance.begin(),distance.end());
               for(int m = 0;m<size;m++){
                  ChunkArr[i][j]->biomes[k][l].distances.push_back(distance[m]);
               }
               ChunkArr[i][j]->biomes[k][l].dist_to_ctr = distance[minDistidx];
               ChunkArr[i][j]->biomes[k][l].dist_to_ctr2 = secondDist;
            }
         }
      }
    }
}

void ChunkMap::PopulateNormals(){
   for(int i = 0;i<width;i++){
      for(int j = 0;j<width;j++){
         for(int k = 1;k<7;k++){
            for(int l = 1;l<7;l++){
               NW_Vec vec1;
               vec1.xpart = sideLengths;
               vec1.ypart =ChunkArr[i][j]->heights[k][l]- ChunkArr[i][j]->heights[k + 1][l];
               vec1.zpart = 0;

               NW_Vec vec2;
               vec2.xpart = 0;
               vec2.ypart = ChunkArr[i][j]->heights[k][l] - ChunkArr[i][j]->heights[k][l + 1];
               vec2.zpart = sideLengths;
               
               NW_Vec cross1 = crossUp(vec1, vec2);

               vec1.xpart = 0;
               vec1.ypart = ChunkArr[i][j]->heights[k][l]- ChunkArr[i][j]->heights[k][l+1];
               vec1.zpart = sideLengths;

               vec2.xpart = -sideLengths;
               vec2.ypart = ChunkArr[i][j]->heights[k][l]-ChunkArr[i][j]->heights[k-1][l];
               vec2.zpart = 0;

               NW_Vec cross2  = crossUp(vec1,vec2);

               vec1.xpart = -sideLengths;
               vec1.ypart = ChunkArr[i][j]->heights[k][l]-ChunkArr[i][j]->heights[k - 1][l];
               vec1.zpart = 0;

               vec2.xpart = 0;
               vec2.ypart = ChunkArr[i][j]->heights[k][l]-ChunkArr[i][j]->heights[k][l - 1];
               vec2.zpart = -sideLengths;

               NW_Vec cross3  = crossUp(vec1,vec2);


               vec1.xpart = 0;
               vec1.ypart = ChunkArr[i][j]->heights[k][l]- ChunkArr[i][j]->heights[k][l-1];
               vec1.zpart = -sideLengths;
               
               vec2.xpart = sideLengths;
               vec2.ypart = ChunkArr[i][j]->heights[k][l]-ChunkArr[i][j]->heights[k+1][l];
               vec2.zpart = 0;

               NW_Vec cross4  = crossUp(vec1,vec2);


               NW_Vec temp_;
               temp_.xpart = (cross1.xpart+cross2.xpart+cross3.xpart+cross4.xpart)/4;
               temp_.ypart = (cross1.ypart+cross2.ypart+cross3.ypart+cross4.ypart)/4;
               temp_.zpart = (cross1.zpart+cross2.zpart+cross3.zpart+cross4.zpart)/4;
               // Calculate the cross product
               ChunkArr[i][j]->normals[k][l] = temp_;
            }
         }

      }
   }
}

void ChunkMap::fixEdges(){

}

void ChunkMap::PopulateHeights(){

   int voronoi =10;
   int voronoi2  =40;
   vector<XYpoint> voronoi1;

   for(int i = 0;i<voronoi2;i++){
      XYpoint temp;
      temp.x = rand()%((int)sideLengths*width*7);
      temp.z = rand()%((int)sideLengths*width*7);
      voronoi1.push_back(temp);
   }



   for(int i = 0;i<width;i++){
      for(int j = 0;j<width;j++){
         for(int k = 0;k<8;k++){
            for(int l = 0;l<8;l++){
               double curX = ChunkArr[i][j]->x+sideLengths*k;
               double curZ = ChunkArr[i][j]->z+sideLengths*l;

               std::vector<double> distance;
               std::vector<double> distance2;

               for(int m = 0;m<voronoi;m++){
                  double d = sqrt(pow((curX-voronoi1[m].x),2)+pow((curZ-voronoi1[m].z),2));
                  distance.push_back(d);
               }
               for(int m = 0;m<voronoi2;m++){
                  double d = sqrt(pow((curX-voronoi1[m].x),2)+pow((curZ-voronoi1[m].z),2));
                  distance2.push_back(d);
               }

               int minDistidx = 0;
               double minDist = distance[0];
               for(int m = 1;m<voronoi;m++){
                  if(distance[m]<minDist){
                     minDist = distance[m];
                     minDistidx = m;
                  }
               }

               int minDistidx2 = 0;
               double minDist2 = distance2[0];
               for(int m = 1;m<voronoi2;m++){
                  if(distance2[m]<minDist2){
                     minDist2 = distance2[m];
                  }
               }
               Biome* this_biome = &ChunkArr[i][j]->biomes[k][l];
               double multiplier = ((abs(this_biome->distances[1]-this_biome->distances[0]))/this_biome->distances[1]);
               // int size = this_biome->distances.size();
               // for(int )

               

                  // Color temp;
                  // temp.r = multiplier;
                  // temp.g = multiplier;
                  // temp.b = multiplier;

                  // this_biome->BiomeColor = temp;
               if(ChunkArr[i][j]->biomes[k][l].name == 'm'){
                  ChunkArr[i][j]->heights[k][l] = (distance[minDistidx]/2)*multiplier;
                  //if(ChunkArr[i][j])
               }
               if(ChunkArr[i][j]->biomes[k][l].name == 'd'){
                  ChunkArr[i][j]->heights[k][l] = (distance[minDistidx]/16)*multiplier;
               }
               if(ChunkArr[i][j]->biomes[k][l].name == 's'){
                  ChunkArr[i][j]->heights[k][l] = (-1*((minDist2))+10)*multiplier;
               }
            }
         }
      }
    }
   
   cout<<"successfully generated noise"<<endl;
}


ChunkMap::~ChunkMap(){
   for(int i = 0;i<width;i++){
      for(int j = 0;j<width;j++){
         delete ChunkArr[i][j];
      }
   }
   int size = BiomeDeter.size();
   for(int i = 0;i<size;i++){
      delete BiomeDeter[i];
   }
   size = allBiomes.size();
   for(int i = 0;i<size;i++){
      delete allBiomes[i];
   }

}

void ChunkMap::PopulateChunks(){
   ChunkArr[0][0]= new Chunk(0,0);
   for(int i = 1;i<width;i++){
      ChunkArr[i][0] = new Chunk(ChunkArr[i-1][0]->X_Max,0);
   }

   for(int j = 1;j<width;j++){
      ChunkArr[0][j] = new Chunk(0,ChunkArr[0][j-1]->Z_Max);
   }

   for(int i = 0;i<width;i++){
      for(int j = 1;j<width;j++){
         ChunkArr[i][j] = new Chunk(ChunkArr[i][j-1]->x,ChunkArr[i][j-1]->Z_Max);
      }
   }
}

void ChunkMap::Draw(double x,double z){
   int realX = (x/(7*sideLengths))+0.5;
   int realZ = (z/(7*sideLengths))+0.5;

   for(int i = realX-renderDistance;i<realX+renderDistance;i++){
      for(int j = realZ-renderDistance;j<realZ+renderDistance;j++){
         if((i<width && i >= 0)&&(j<width && j>=0)){
            ChunkArr[i][j]->Draw();
         }
      }
   }
}



