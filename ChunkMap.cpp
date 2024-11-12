
#include<stdlib.h>
#include "ProjectEX.h"
#include <iostream>
#include <algorithm>

using namespace std;

void DrawObj(Obj obj,double x, double y, double z){
   glDisable(GL_COLOR_MATERIAL);
   float Emission[]  = {0.0,0.0,0.0,1.0};
   float Specular[]  = {0,0,0,0};
   float Shinyness[] = {0};
   const float RGBA[4] = {1,1,1,1}; 

   glMaterialfv(GL_FRONT_AND_BACK,GL_SHININESS,Shinyness);
   glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT,RGBA);
   glMaterialfv(GL_FRONT_AND_BACK,GL_DIFFUSE,RGBA);
   glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,Specular);
   glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,Emission);


   glPushMatrix();

   glColor3d(1,1,1);
   glTranslated(x,y,z);
   glScaled(obj.scale,obj.scale,obj.scale);
   glRotated(obj.rotate,0,1,0);
   glCallList(obj.obj);
   glPopMatrix();
   glEnable(GL_COLOR_MATERIAL);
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

void Chunk::Draw(char type,unsigned int* textures){

   if(type == 's'){
      int size = objects.size();
      for(int i = 0;i<size;i++){
         
         DrawObj(objects[i],this->x+objects[i].x_idx*sideLengths,heights[objects[i].x_idx][objects[i].z_idx],this->z+objects[i].z_idx*sideLengths);
      }
   }


    glPushMatrix();
    glTranslated(this->x,0,this->z);
    glColor3d(0,0,0);

   
   float Emission[]  = {0.0,0.0,0.0,1.0};
   float Specular[]  = {0,0,0,0};
   float Shinyness[] = {0};
   const float RGBA[4] = {1,1,1,1}; 

   glMaterialfv(GL_FRONT_AND_BACK,GL_SHININESS,Shinyness);
   glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT,RGBA);
   glMaterialfv(GL_FRONT_AND_BACK,GL_DIFFUSE,RGBA);
   glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,Specular);
   glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,Emission);
   


   if(type == 's'){
      // glEnable(GL_TEXTURE_2D);
      // 
      int index = -1;
      //if(biomes[0][0].name == 'p'){
         glEnable(GL_TEXTURE_2D);
         glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);

      
      bool belowZero = false;
      for(int i = 0;i<7;i++){
         

         //glBegin(GL_QUADS);
         for(int j = 0;j<7;j++){
            int index2 = index;
            if(biomes[i][j].name == 'm'){
               index = 1;
            }else{
               index = 0;
            }

            if(index != index2){
               glBindTexture(GL_TEXTURE_2D,textures[index]);
            }

            glBegin(GL_QUADS);

            glTexCoord2f(0,0);
            glNormal3d(normals[i][j].xpart,normals[i][j].ypart,normals[i][j].zpart);
            glColor3d(biomes[i][j].BiomeColor.r,biomes[i][j].BiomeColor.g,biomes[i][j].BiomeColor.b);
            //if(i == 8 || i == 0 || j == 8 || j == 0) glColor3d(1,0,0);
            glVertex3d(sideLengths*i,heights[i][j],sideLengths*j);
            if(heights[i][j]<-5 || heights[i+1][j]<-5 ||heights[i+1][j+1]<-5 ||heights[i][j+1]<-5){
               belowZero = true;
            }

            glTexCoord2f(1,0);
            glNormal3d(normals[i+1][j].xpart,normals[i+1][j].ypart,normals[i+1][j].zpart);
            glColor3d(biomes[i+1][j].BiomeColor.r,biomes[i+1][j].BiomeColor.g,biomes[i+1][j].BiomeColor.b);
            //if(i == 8 || i == 0 || j == 8 || j == 0) glColor3d(1,0,0);
            glVertex3d(sideLengths*(i+1),heights[i+1][j],sideLengths*j);

            glTexCoord2f(1,1);
            glNormal3d(normals[i+1][j+1].xpart,normals[i+1][j+1].ypart,normals[i+1][j+1].zpart);
            glColor3d(biomes[i+1][j+1].BiomeColor.r,biomes[i+1][j+1].BiomeColor.g,biomes[i+1][j+1].BiomeColor.b);
            //if(i == 8 || i == 0 || j == 8 || j == 0) glColor3d(1,0,0);
            glVertex3d(sideLengths*(i+1),heights[i+1][j+1],sideLengths*(j+1));

            glTexCoord2f(0,1);
            glNormal3d(normals[i][j+1].xpart,normals[i][j+1].ypart,normals[i][j+1].zpart);
            glColor3d(biomes[i][j+1].BiomeColor.r,biomes[i][j+1].BiomeColor.g,biomes[i][j+1].BiomeColor.b);
            //if(i == 8 || i == 0 || j == 8 || j == 0) glColor3d(1,0,0);
            glVertex3d(sideLengths*i,heights[i][j+1],sideLengths*(j+1));

            

         
            glEnd();
         }
         
         
      }

      if(belowZero){
         glBindTexture(GL_TEXTURE_2D,textures[0]);

         glBegin(GL_QUADS);
         glColor3d(0.24,0.49,0.85);
         glNormal3d(0,1,0);
         glTexCoord2f(0,0);
         glVertex3d(0,-15,0);
         glTexCoord2f(1,0);
         glVertex3d(sideLengths*7,-15,0);
         glTexCoord2f(1,1);
         glVertex3d(sideLengths*7,-15,sideLengths*7);
         glTexCoord2f(0,1);
         glVertex3d(0,-15,sideLengths*7);
         glEnd();
      }
      
      glDisable(GL_TEXTURE_2D);
      


    }else if(type == 'b'){

      glBegin(GL_QUADS);
      glNormal3d(normals[0][0].xpart,normals[0][0].ypart,normals[0][0].zpart);
      glColor3d(biomes[0][0].BiomeColor.r,biomes[0][0].BiomeColor.g,biomes[0][0].BiomeColor.b);
      glVertex3d(0,heights[0][0],0);

      glNormal3d(normals[7][0].xpart,normals[7][0].ypart,normals[7][0].zpart);
      glColor3d(biomes[7][0].BiomeColor.r,biomes[7][0].BiomeColor.g,biomes[7][0].BiomeColor.b);
      glVertex3d(sideLengths*7,heights[7][0],0);

      glNormal3d(normals[7][7].xpart,normals[7][7].ypart,normals[7][7].zpart);
      glColor3d(biomes[7][7].BiomeColor.r,biomes[7][7].BiomeColor.g,biomes[7][7].BiomeColor.b);
      glVertex3d(sideLengths*7,heights[7][7],sideLengths*7);

      glNormal3d(normals[0][7].xpart,normals[0][7].ypart,normals[0][7].zpart);
      glColor3d(biomes[0][7].BiomeColor.r,biomes[0][7].BiomeColor.g,biomes[0][7].BiomeColor.b);
      glVertex3d(0,heights[0][7],sideLengths*7);

      if(heights[0][0]<5||heights[0][1]<5||heights[1][1]<5||heights[1][0]<5){
         glColor3d(0.24,0.49,0.85);
         glNormal3d(0,1,0);
         glVertex3d(0,-15,0);
         glVertex3d(sideLengths*7,-15,0);
         glVertex3d(sideLengths*7,-15,sideLengths*7);
         glVertex3d(0,-15,sideLengths*7);         
      }




      //covering up spots in lod
      glNormal3d(normals[0][0].xpart,normals[0][0].ypart,normals[0][0].zpart);
      glColor3d(biomes[0][0].BiomeColor.r,biomes[0][0].BiomeColor.g,biomes[0][0].BiomeColor.b);
      glVertex3d(0,heights[0][0],0);

      glNormal3d(normals[7][0].xpart,normals[7][0].ypart,normals[7][0].zpart);
      glColor3d(biomes[7][0].BiomeColor.r,biomes[7][0].BiomeColor.g,biomes[7][0].BiomeColor.b);
      glVertex3d(sideLengths*7,heights[7][0],0);

      glNormal3d(normals[0][0].xpart,normals[0][0].ypart,normals[0][0].zpart);
      glColor3d(biomes[0][0].BiomeColor.r,biomes[0][0].BiomeColor.g,biomes[0][0].BiomeColor.b);
      glVertex3d(0,heights[0][0]-25,0);

      glNormal3d(normals[7][0].xpart,normals[7][0].ypart,normals[7][0].zpart);
      glColor3d(biomes[7][0].BiomeColor.r,biomes[7][0].BiomeColor.g,biomes[7][0].BiomeColor.b);
      glVertex3d(sideLengths*7,heights[7][0]-25,0);



      glNormal3d(normals[7][0].xpart,normals[7][0].ypart,normals[7][0].zpart);
      glColor3d(biomes[7][0].BiomeColor.r,biomes[7][0].BiomeColor.g,biomes[7][0].BiomeColor.b);
      glVertex3d(sideLengths*7,heights[7][0],0);

      glNormal3d(normals[7][7].xpart,normals[7][7].ypart,normals[7][7].zpart);
      glColor3d(biomes[7][7].BiomeColor.r,biomes[7][7].BiomeColor.g,biomes[7][7].BiomeColor.b);
      glVertex3d(sideLengths*7,heights[7][7],sideLengths*7);

      glNormal3d(normals[7][0].xpart,normals[7][0].ypart,normals[7][0].zpart);
      glColor3d(biomes[7][0].BiomeColor.r,biomes[7][0].BiomeColor.g,biomes[7][0].BiomeColor.b);
      glVertex3d(sideLengths*7,heights[7][0]-25,0);

      glNormal3d(normals[7][7].xpart,normals[7][7].ypart,normals[7][7].zpart);
      glColor3d(biomes[7][7].BiomeColor.r,biomes[7][7].BiomeColor.g,biomes[7][7].BiomeColor.b);
      glVertex3d(sideLengths*7,heights[7][7]-25,sideLengths*7);


      glNormal3d(normals[7][7].xpart,normals[7][7].ypart,normals[7][7].zpart);
      glColor3d(biomes[7][7].BiomeColor.r,biomes[7][7].BiomeColor.g,biomes[7][7].BiomeColor.b);
      glVertex3d(sideLengths*7,heights[7][7],sideLengths*7);

      glNormal3d(normals[0][7].xpart,normals[0][7].ypart,normals[0][7].zpart);
      glColor3d(biomes[0][7].BiomeColor.r,biomes[0][7].BiomeColor.g,biomes[0][7].BiomeColor.b);
      glVertex3d(0,heights[0][7],sideLengths*7);

      glNormal3d(normals[7][7].xpart,normals[7][7].ypart,normals[7][7].zpart);
      glColor3d(biomes[7][7].BiomeColor.r,biomes[7][7].BiomeColor.g,biomes[7][7].BiomeColor.b);
      glVertex3d(sideLengths*7,heights[7][7]-25,sideLengths*7);

      glNormal3d(normals[0][7].xpart,normals[0][7].ypart,normals[0][7].zpart);
      glColor3d(biomes[0][7].BiomeColor.r,biomes[0][7].BiomeColor.g,biomes[0][7].BiomeColor.b);
      glVertex3d(0,heights[0][7]-25,sideLengths*7);



      glNormal3d(normals[0][7].xpart,normals[0][7].ypart,normals[0][7].zpart);
      glColor3d(biomes[0][7].BiomeColor.r,biomes[0][7].BiomeColor.g,biomes[0][7].BiomeColor.b);
      glVertex3d(0,heights[0][7],sideLengths*7);

      glNormal3d(normals[0][0].xpart,normals[0][0].ypart,normals[0][0].zpart);
      glColor3d(biomes[0][0].BiomeColor.r,biomes[0][0].BiomeColor.g,biomes[0][0].BiomeColor.b);
      glVertex3d(0,heights[0][0],0);

      glNormal3d(normals[0][7].xpart,normals[0][7].ypart,normals[0][7].zpart);
      glColor3d(biomes[0][7].BiomeColor.r,biomes[0][7].BiomeColor.g,biomes[0][7].BiomeColor.b);
      glVertex3d(0,heights[0][7]-25,sideLengths*7);

      glNormal3d(normals[0][0].xpart,normals[0][0].ypart,normals[0][0].zpart);
      glColor3d(biomes[0][0].BiomeColor.r,biomes[0][0].BiomeColor.g,biomes[0][0].BiomeColor.b);
      glVertex3d(0,heights[0][0]-25,0);

      glEnd();


    }
    glPopMatrix();
   
}






ChunkMap::ChunkMap(int width_,int renderDistance_,int seed){
   
   srand(seed);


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

void ChunkMap::AddTexture(unsigned int name, int index){
   cout<<"adding texture: "<<index<<endl;
   texture[index] = name;
}

void ChunkMap::AddObject(int obj,char name,char biom,double scale_,double* color){

   Obj objtemp;
   
   objtemp.scale = scale_;
   objtemp.obj = obj;
   objtemp.name = name;
   objtemp.biomename = biom;

   allObjects.push_back(objtemp);
   
}



void ChunkMap::PopulateBiomes(){
   int biomeVoronoi = width/2;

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
                  double d = pow((curX-BiomeDeter[m]->position.x),2)+pow((curZ-BiomeDeter[m]->position.z),2);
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
            int prob = rand()%25;
            if(prob <= 7){
               int x_idx = rand()%6+1;
               int z_idx = rand()%6+1;
               int size = allObjects.size();
               for(int m = 0;m<size;m++){
                  if(ChunkArr[i][j]->biomes[x_idx][z_idx].name == allObjects[m].biomename){
                     ChunkArr[i][j]->objects.push_back(allObjects[m]);
                     int size2 = ChunkArr[i][j]->objects.size();
                     ChunkArr[i][j]->objects[size2-1].x_idx = x_idx;
                     ChunkArr[i][j]->objects[size2-1].z_idx = z_idx;
                     double scalemult = (rand()%25)/8+1;
                     double rotate = rand()%360;
                     //cout<<scalemult<<endl;
                     ChunkArr[i][j]->objects[size2-1].scale *=scalemult;
                     ChunkArr[i][j]->objects[size2-1].rotate = rotate;

                  }else{
                     //cout<<ChunkArr[i][j]->biomes[x_idx][z_idx].name<<"!="<<allObjects[m].biomename<<endl;
                  }
               }
               
            }  

      }
    }
}

void ChunkMap::PopulateNormals(){
   for(int i = 0;i<width;i++){
      for(int j = 0;j<width;j++){
         for(int k = 0;k<7;k++){
            for(int l = 0;l<7;l++){
               NW_Vec vec1;
               vec1.xpart = sideLengths;
               vec1.ypart =ChunkArr[i][j]->heights[k][l]- ChunkArr[i][j]->heights[k + 1][l];
               vec1.zpart = 0;

               NW_Vec vec2;
               vec2.xpart = 0;
               vec2.ypart = ChunkArr[i][j]->heights[k][l] - ChunkArr[i][j]->heights[k][l + 1];
               vec2.zpart = sideLengths;
               
               NW_Vec cross1 = crossUp(vec1, vec2);


               if(l == 0){
                  if((j-1)>=0){
                     //cout<<"first"<<endl;
                     ChunkArr[i][j-1]->normals[k][7] = cross1;
                  }
               }
               if(k == 0){
                  if((i-1)>=0){
                     //cout<<"second"<<endl;
                     ChunkArr[i-1][j]->normals[7][l] = cross1;
                  }
               }

               if(l == 0 && k == 0){
                  if(i-1>=0 && j-1>=0){
                     ChunkArr[i-1][j-1]->normals[7][7] = cross1;
                  }
                  
               }

               ChunkArr[i][j]->normals[k][l] = cross1;//temp_;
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
                  double d = pow((curX-voronoi1[m].x),2)+pow((curZ-voronoi1[m].z),2);
                  distance.push_back(d);
               }

               for(int m = 0;m<voronoi2;m++){
                  double d = pow((curX-voronoi1[m].x),2)+pow((curZ-voronoi1[m].z),2);
                  distance2.push_back(d);
               }


               sort(distance2.begin(),distance2.end());
               sort(distance.begin(),distance.end());



               Biome* this_biome = &ChunkArr[i][j]->biomes[k][l];
               this_biome->distances[1] = sqrt(this_biome->distances[1]);
               this_biome->distances[0]= sqrt(this_biome->distances[0]);
               double multiplier = ((abs(this_biome->distances[1])-this_biome->distances[0]))/(this_biome->distances[1]);



               double sqrtdstidx0 = sqrt(distance[0]);
               double sqrtdst2idx0 = sqrt(distance2[0]);
               if(ChunkArr[i][j]->biomes[k][l].name == 'm'){
                  ChunkArr[i][j]->heights[k][l] = sqrtdstidx0*multiplier/3;
                  //if(ChunkArr[i][j])
               }
               if(ChunkArr[i][j]->biomes[k][l].name == 'd'){
                  ChunkArr[i][j]->heights[k][l] = (sqrtdst2idx0/16)*multiplier;
               }
               if(ChunkArr[i][j]->biomes[k][l].name == 's'){
                  ChunkArr[i][j]->heights[k][l] = ((-1*(sqrtdst2idx0*0.5))+10)*multiplier;
                  if(ChunkArr[i][j]->heights[k][l]<=-10){
                     ChunkArr[i][j]->biomes[k][l].BiomeColor.r = 0.95;
                     ChunkArr[i][j]->biomes[k][l].BiomeColor.g = 0.93;
                     ChunkArr[i][j]->biomes[k][l].BiomeColor.b = 0.55;
                  }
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

double ChunkMap::Draw(double x,double z){
   int realX = (x/(7*sideLengths));
   int realZ = (z/(7*sideLengths));
   double double1 = realX+8*renderDistance;
   double double2 = realZ+8*renderDistance;

   for(int i = realX-8*renderDistance;i<double1;i++){
      for(int j = realZ-8*renderDistance;j<double2;j++){
         if((i<width && i >= 0)&&(j<width && j>=0)){
            if((j>=realZ-renderDistance && j<=realZ+renderDistance)&&(i>=realX-renderDistance && i<=realX+renderDistance)){
               ChunkArr[i][j]->Draw('s',texture);
            }else{
               ChunkArr[i][j]->Draw('b',texture);
            }
         }
      }
   }
   if((realX >= width || realZ >= width)||(realX <=0 || realZ <= 0)){
      return 0;
   }else{
      return this->getHeight(ChunkArr[realX][realZ],x,z);
   }
   

}

double ChunkMap::getHeight(Chunk* chunk,double x,double z){
   double dou_realX = (x - chunk->x)/(sideLengths);
   double dou_realZ = (z - chunk->z)/(sideLengths);

   int real_X = (int)dou_realX;
   int real_Z = (int)dou_realZ;

   double diffX = dou_realX - (double)real_X;
   double diffZ = dou_realZ - (double)real_Z;

   


   NW_Vec vec3;
   double ycoord;
   if(diffX>=0.5 && diffZ>=0.5){
      ycoord = chunk->heights[real_X+1][real_Z+1];
      NW_Vec vec1;
      vec1.xpart = -1;
      vec1.ypart = chunk->heights[real_X+1][real_Z+1] - chunk->heights[real_X][real_Z+1];
      vec1.zpart = 0;

      NW_Vec vec2;
      vec2.xpart = 0;
      vec2.ypart = chunk->heights[real_X+1][real_Z+1] - chunk->heights[real_X+1][real_Z];
      vec2.zpart = -1;
      vec3 = crossUp(vec1,vec2);
      vec3 = chunk->normals[real_X+1][real_Z+1];
      
   }else if(diffX>=0.5){
      ycoord = chunk->heights[real_X+1][real_Z];
      
      NW_Vec vec1;
      vec1.xpart = 0;
      vec1.ypart = chunk->heights[real_X+1][real_Z]-chunk->heights[real_X+1][real_Z+1] ;
      vec1.zpart = 1;

      NW_Vec vec2;
      vec2.xpart = -1;
      vec2.ypart = chunk->heights[real_X+1][real_Z] -chunk->heights[real_X][real_Z];
      vec2.zpart = 0;
      vec3 = crossUp(vec1,vec2);
      vec3 = chunk->normals[real_X+1][real_Z];
   }else if(diffZ>=0.5){

      ycoord = chunk->heights[real_X][real_Z+1];
      //cout<<"mode2"<<endl;
      NW_Vec vec1;
      vec1.xpart = 0;
      vec1.ypart = chunk->heights[real_X][real_Z+1] - chunk->heights[real_X+1][real_Z+1];
      vec1.zpart = 1;


      NW_Vec vec2;
      vec2.xpart = -1;
      vec2.ypart = chunk->heights[real_X][real_Z+1] - chunk->heights[real_X][real_Z];
      vec2.zpart = 0;

      vec3 = crossUp(vec1,vec2);
      vec3 = chunk->normals[real_X][real_Z+1];

   }else{
      ycoord = chunk->heights[real_X][real_Z];
      NW_Vec vec1;
      vec1.xpart = 1;
      vec1.ypart = chunk->heights[real_X][real_Z] - chunk->heights[real_X+1][real_Z];
      vec1.zpart = 0;

      NW_Vec vec2;
      vec2.xpart = 0;
      vec2.ypart = chunk->heights[real_X][real_Z] - chunk->heights[real_X][real_Z+1];
      vec2.zpart = 1;
      vec3 = crossUp(vec1,vec2);
      vec3 = chunk->normals[real_X][real_Z];
   }

   double d = vec3.xpart*real_X+vec3.ypart*ycoord+vec3.zpart*real_Z;
   
   return (-vec3.xpart*dou_realX-vec3.zpart*dou_realZ+d)/(vec3.ypart);
}



