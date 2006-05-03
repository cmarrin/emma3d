/*    gtowrl is the program to translate *.g *.g.color files which were
      generated using plyread.c to *.wrl.

      usage:
      gtowrl input output color

      input -- input file *.g
      output -- output file name
      color -- 0 - 9 for segment color designed in the program
               -1 for *.g.color
      scale -- scale factor
	       
   	       */

#include <stdio.h>

float colortable[10][3] = {{.749,.601,.462},{0.6,0.0745,0.1137},
			   {0.054,0.233,0.39},
			  {.5,0.,.5},{0,0,1},{.60,.77,.87},
			  {0,.5,0},{.61,.98,.61},{.93,.91,.67},{.8,.8,.8}};

main(int argc, char *argv[]) {
  FILE *input, *output, *colorfile;
  int i, idummy, vertexNum, faceNum, i1,i2,i3, segcolor, atoi();
  float x,y,z,factor;
  double scale,atof();
  char buf[20];
  
  input = fopen(argv[1], "r");
  output = fopen(argv[2], "w");
  segcolor = atoi(argv[3]);

  if (segcolor == -1) colorfile = fopen((char *)strcat(argv[1], ".color"), "r");
  scale = atof(argv[4]);

  fscanf(input, "%d %d %d %d\n", &idummy, &vertexNum, &faceNum, &idummy);
  fscanf(input, "%d %d\n", &idummy, &idummy);
  fprintf(output, "#VRML V2.0 utf8\n");
  fprintf(output, "Transform {children [");
  if (segcolor == -1) 
    fprintf(output, "
Shape {appearance Appearance {
    material Material {diffuseColor 0 0 0}}\n");
  else 
    fprintf(output, "
Shape {appearance Appearance { 
    material Material {diffuseColor %f %f %f}}\n",colortable[segcolor][0],
	colortable[segcolor][1],colortable[segcolor][2]);
  fprintf(output, "
geometry IndexedFaceSet {solid FALSE
                 coord Coordinate {point [\n");
  fflush(output);
  for (i=0; i<vertexNum; i++) {
    fscanf(input, "%f %f %f\n", &x,&y,&z);
    x=x*scale;
    y=y*scale;
    z=z*scale;

    fprintf(output, "%f %f %f\n", x,y,z);
  }
  fprintf(output, "]}\n");

  fprintf(output, "coordIndex [\n");
  for (i=0; i<faceNum; i++) {
    fscanf(input, "%d %d %d\n", &i1,&i2,&i3);
    //fprintf(output, "f %d %d %d\n", i1-1,i2-1,(-i3)-1);
    fprintf(output, "%d %d %d -1\n", i1-1,i2-1,(-i3)-1);
  }
  fprintf(output, "]\n");

  if (segcolor==-1) {
    fprintf(output, "colorPerVertex TRUE\ncolor Color {color [\n");
    fgets(buf, 200, colorfile);
    for (i=0; i<vertexNum; i++) {
      fscanf(colorfile, "%d %d %d\n", &i1, &i2, &i3);
      fprintf(output, "%f %f %f\n", i1/255., i2/255., i3/255.);
    }
    fprintf(output, "]}\n");
  }
  fprintf(output, "}}]}\n");
  
}
    





