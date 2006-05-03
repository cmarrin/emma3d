/*
// ====================================================================
// 
// = FILENAME
//   plyread.c
//
// = DESCRIPTION
//   program to read a cyberware whole body scan (zippered ply file
//   from CyPie)
// 
//  THE AUTHORS DISCLAIM ALL WARRANTIES WITH RESPECT TO THIS SOFTWARE, EXPRESS,
//  IMPLIED, OR OTHERWISE, INCLUDING WITHOUT LIMITATION, ALL WARRANTIES
//  OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE OR
//  NONINFRINGEMENT. SGI SHALL NOT BE LIABLE FOR ANY SPECIAL, INCIDENTAL,
//  OR CONSEQUENTIAL DAMAGES, INCLUDING, WITHOUT LIMITATION, LOST
//  REVENUES, LOST PROFITS, OR LOSS OF PROSPECTIVE ECONOMIC ADVANTAGE,
//  RESULTING FROM THE USE OR MISUSE OF THIS SOFTWARE.  
//
// = NOTES
//   Compile on a Silicon Graphics system using:
//     cc -g -c plylib.c
//     cc -g -o plyread plyread.c plylib.o 
//   Compiles on IRIX 5.x and 6.x assuming appropriate compilers and
//   and libraries are installed.  An effort has been made to minimize
//   the number of files by including information that would normally
//   reside in header files in .c files.  This code is only provided
//   as an example and not intended to be used as is.
//
// ====================================================================
*/

#include <stdio.h>
#include <sys/types.h>
#include <errno.h>
#include "plylibWin.h"

typedef long RGB;
typedef unsigned char boolean;
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif


/*  change BITS to change size of color fields in word  */
#define RED_BITS (8)
#define GRN_BITS (8)
#define BLU_BITS (8)

/*  change SHIFTS to change color order in word  */
#define RED_SHIFT (GRN_BITS + BLU_BITS)
#define GRN_SHIFT (BLU_BITS)
#define BLU_SHIFT (0)

/*  these are all automatic when BITS and SHIFTS are defined  */
#define RED_MASK ((1 << RED_BITS) - 1)
#define GRN_MASK ((1 << GRN_BITS) - 1)
#define BLU_MASK ((1 << BLU_BITS) - 1)

#define RED_VAL(v) ((v >> RED_SHIFT) & RED_MASK) 
#define GRN_VAL(v) ((v >> GRN_SHIFT) & GRN_MASK) 
#define BLU_VAL(v) ((v >> BLU_SHIFT) & BLU_MASK) 

#define TO_RED(v) (((RGB) v & RED_MASK) << RED_SHIFT)
#define TO_GRN(v) (((RGB) v & GRN_MASK) << GRN_SHIFT)
#define TO_BLU(v) (((RGB) v & BLU_MASK) << BLU_SHIFT)

/* local prototypes */
//void usage(unsigned char* name);
void usage(char* name);
int read_ply (char *filename, float *convert_factor, float** verticies,
              int** edgelist, RGB** colors, int* numVert, int* numPoly);

/*****************************************************************/
/** main - read in verticies and polygons (and optional color   **/
/**        of a cyberware whole body scan                       **/
/*****************************************************************/
int main (int argc, char* argv[])
{
  int argNum = 1;
  float convert_factor = DEFAULT_CONVERT_FACTOR;
  char* inputFilename = NULL;
  char* movieFilename = NULL;
  char* colorFilename = NULL;
  FILE* infile = NULL;
  FILE* movie = NULL;
  FILE* movie_color = NULL;
  int return_status = 0;
  float* verticies = NULL;
  int* edgelist = NULL;
  RGB* colors = NULL;
  int numVert = 0;
  int numPoly = 0;
  float* vertexPtr = NULL;
  int vertex = 0;
  int edgeIndex = 0;
  int polygon = 0;
  

  /* command line processing */
  if (argc < 2 || argc > 4)
  {
    usage(argv[0]);
    exit(0);
  }
  while (argNum < argc)
  {
    if (strcmp(argv[argNum],"-h") == 0)
    {
      usage(argv[0]);
      exit(0);
    }
    else if (strcmp(argv[argNum],"-scale") == 0)
    {
      argNum++;
      convert_factor = atof(argv[argNum++]);
    }
    else
    {
      inputFilename = (char *)malloc(100*sizeof(char));
      strcpy(inputFilename, argv[argNum++]);
      //inputFilename = strdup(argv[argNum++]);
      printf("Input filename: %s\n", inputFilename);
    }
  }
  printf("Input conversion factor: %f\n",convert_factor);
  
  /* open the input file */
  infile = fopen(argv[1], "r");
  if (infile == NULL)
  {
    printf ("Could not open input file %s\n", argv[1]);
    exit(2);
  }

  /* open output files */
  movieFilename = (char*) malloc(strlen(inputFilename) + 3);
  colorFilename = (char*) malloc(strlen(inputFilename) + 9);
  strcpy(movieFilename, inputFilename);
  strtok(movieFilename, ".");
  strcat(movieFilename, ".g");
  strcpy(colorFilename, movieFilename);
  strcat(colorFilename, ".color");
  movie = fopen(movieFilename, "w");
  movie_color = fopen(colorFilename, "w");
  if (movie == NULL || movie_color == NULL)
  {
    printf("Could not open output files\n");
    exit(3);
  }

  /* read the data in the ply file */
  return_status = read_ply(inputFilename, &convert_factor, &verticies, &edgelist, &colors,
                           &numVert, &numPoly);
  if (return_status != 0)
  { printf ("Failed To Read %s (%d)", inputFilename, return_status);
    exit(4);
  }

  /* info */
  printf("%d verticies, %d polygons, %d edges\n", numVert, numPoly, numPoly * 3);
  
  /* write movie.byu header */
  fprintf(movie, "%d %d %d %d\n%d %d\n", 1, numVert, numPoly, numPoly * 3, 1, numPoly);
  printf("writing %s and %s\n", movieFilename, colorFilename);
  
  /* write color file header */
  fprintf(movie_color, "movie.g %d 1\n", numVert);

  /* write movie.byu and color files */
  vertexPtr = verticies;
  for (vertex = 0; vertex < numVert; vertex++)
  {
    fprintf(movie, "%f %f %f\n", vertexPtr[X], vertexPtr[Y], vertexPtr[Z]);
    if (colors != NULL)
    {
      fprintf(movie_color, "%d %d %d\n", RED_VAL(colors[vertex]),
              GRN_VAL(colors[vertex]), BLU_VAL(colors[vertex]));
    }
    vertexPtr += XYZ;
  }

  /* write out the polygons */
  edgeIndex = 0;
  for (polygon = 0; polygon < numPoly; polygon++)
  {
    do 
    {
      fprintf(movie, "%d ", edgelist[edgeIndex]);
    } while (edgelist[edgeIndex++] > 0);
    fprintf(movie, "\n");
  }
  
  /* close the files */
  fclose(infile);
  fclose(movie);
  fclose(movie_color);
  
  /* free malloc'ed memory */
  free(inputFilename);
  free(verticies);
  free(edgelist);
  free(movieFilename);
  if (colors != NULL)
  {
    free(colors);
    free(colorFilename);
  }
  
  /* exit successfully */
  //return 1;
  exit(0);
}

void usage(char* name)
{
  printf("usage: %s <filename> [-scale factor]\n", name);
}


/*****************************************************************/
/** read_ply - read in a ply file and convert to movie.byu form **/
/** in: filename - name of file to read                         **/
/**     convert_factor - multiplier from raw coords to final    **/
/** out: obj - movie object filled with data from file          **/
/**      usptr - pointer to color information or NULL if none   **/
/*****************************************************************/
int read_ply (char *filename, float *convert_factor, float** verticies,
              int** edgelist, RGB** colors, int* numVert, int* numPoly)
{
  FILE *infile;
  RGB redval, grnval, bluval;

  PL_PLY_INFO info;
  PL_ELEMENT elements [PL_MAX_ELEMENTS];
  PL_PROPERTY properties [PL_MAX_PROPERTIES];
  PL_PROPERTY *prop;

  int blu;
  int edge_index;
  int elt;
  int face_element;
  int grn;
  int item;
  int list_count;
  int list_offset;
  int poly;
  int red;
  int result;
  int vert;
  int vert_index;
  int vertex_element;
  int x, y, z;
  boolean color_is_available;

  float *vptr;

  uchar_t ucval;
  uchar_t record [PL_MAX_RECORD];
  uchar_t vert_list [PL_MAX_RECORD];

  /* open file */
  infile = fopen (filename, "r");
  if (infile == (FILE *) NULL)
  { printf ("Could Not Open %s (%d)\n", filename, errno);
    return (-1);
  }

  /*  read in file header  */
  result = PL_read_header (infile, &info, elements, properties);
  if (result < 0)
  { printf ("Could Not Read %s (%d)\n", filename, result);
    return (-2);
  }

  /*  locate vertex properties in file  */
  vertex_element = PL_find_element ("vertex", elements, info.nelements);
  if (vertex_element < 0)
  { printf ("The Vertex Element Is Missing From The File.\n");
    return (-3);
  }

  /*  geometric vertex properties  */
  x = PL_find_property (vertex_element, "x", properties, info.nproperties);
  y = PL_find_property (vertex_element, "y", properties, info.nproperties);
  z = PL_find_property (vertex_element, "z", properties, info.nproperties);
  if (x < 0 || y < 0 || z < 0)
  { printf ("The X, Y, or Z property is missing.\n");
    return (-4);
  }
  if (properties[x].type != PL_property_type ("float") ||
      properties[y].type != PL_property_type ("float") ||
      properties[z].type != PL_property_type ("float"))
  { printf ("X, Y, and Z need to be defined as floats.\n");
    return (-5);
  }

  /*  color vertex properties  */
  red = PL_find_property (vertex_element, "red",   properties, info.nproperties);
  grn = PL_find_property (vertex_element, "green", properties, info.nproperties);
  blu = PL_find_property (vertex_element, "blue",  properties, info.nproperties);
  if (red >= 0 && grn >= 0 && blu >= 0)
  { printf ("Color Is Available in %s (%d,%d,%d)\n", filename, red, grn, blu);
    color_is_available = TRUE;
  }
  else
  {
    color_is_available = FALSE;
  }

  /*  locate face element in file  */
  face_element = PL_find_element ("face", elements, info.nelements);
  if (face_element < 0)
  { printf ("The Face Element Is Missing From The File.\n");
    return (-6);
  }
  vert_index = PL_find_property (face_element, "vertex_indices",
                                 properties, info.nproperties);
  if (vert_index < 0)
  { printf ("The Vertex_indices property is missing.\n");
    return (-7);
  }

  if (elements[vertex_element].count <= 0 || elements[face_element].count <= 0)
  { printf ("%s Is Not A PLY File With Vertexes and Faces\n", filename);
    printf ("Either The Vertex Count Or The Face Count Is Missing\n");
    return (-8);
  }

  *numVert = elements[vertex_element].count;
  *numPoly = elements[face_element].count;

  /* allocate space for vertices and faces */
  *verticies = (float*) malloc (sizeof(float) * (*numVert) * XYZ);
  *edgelist = (int*) malloc (sizeof(int) * (*numPoly) * 3);
  if (verticies == NULL || edgelist == NULL)
  {
    printf("Could not allocate memory for verticies and polygons.\n");
    exit(-9);
  }
  
  if (color_is_available)
  {
    *colors = (RGB*) malloc (sizeof(RGB) * elements[vertex_element].count);
    if (colors == NULL)
    {
      printf("Could not allocate memory for colors.\n");
      return(-9);
    }
  }
  
  for (elt = 0; elt < info.nelements; elt++)
  {
    /*  read in vertexes  */
    if (strcmp (elements[elt].name, "vertex") == 0)
    { printf ("vertex element found\n");
      vptr = *verticies; 

      for (vert = 1; vert <= (*numVert); vert++) 
      { PL_record (infile, info.format, elt,
                   properties, info.nproperties, record);
        /*  NOTE: this assumes that vertexes is a non-list element  */
        PL_field (&properties[x], record, (uchar_t *) &vptr[X],0);
        PL_field (&properties[y], record, (uchar_t *) &vptr[Y],0);
        PL_field (&properties[z], record, (uchar_t *) &vptr[Z],0);
        vptr[X] *= *convert_factor;
        vptr[Y] *= *convert_factor;
        vptr[Z] *= *convert_factor;
        vptr += XYZ;

        if (*colors != NULL)
        { 
	  PL_field (&properties[red], record, (uchar_t *) &ucval,1);
          redval = (RGB) ucval;
          PL_field (&properties[grn], record, (uchar_t *) &ucval,1);
          grnval = (RGB) ucval;
          PL_field (&properties[blu], record, (uchar_t *) &ucval,1);
          bluval = (RGB) ucval;
          (*colors)[vert-1] = TO_RED(redval) | TO_GRN(grnval) | TO_BLU(bluval);
        }
      }
    }
    else if (strcmp (elements[elt].name, "face") == 0)
    { printf ("face element found\n");
      prop = &properties[vert_index];
      if (prop->ctyp != PL_property_type ("null"))
      { edge_index = 0;
        for (poly = 0; poly < elements[face_element].count; poly++)
        { PL_record (infile, info.format, elt,
                     properties, info.nproperties, record);
          PL_field (prop, record, vert_list,1);
          list_count = PL_extract_integer (vert_list, prop->ctyp);
          list_offset = PL_sizeof_type (prop->ctyp);

          if (list_count != 3)
            printf ("poly %d list_count=%d\n", poly, list_count);

          for (vert = 0; vert < list_count; vert++)
          { (*edgelist)[edge_index++] =
                       PL_extract_integer (&vert_list[list_offset], prop->type) + 1;
            list_offset += PL_sizeof_type (prop->type);
          }
          (*edgelist)[edge_index-1] = -((*edgelist)[edge_index-1]);
        }
        if (edge_index != elements[face_element].count * 3)
        { printf ("Wrong Edge Count %d:%d\n", edge_index, elements[face_element].count * 3);
          free (colors);
          fclose (infile);
          return (-11);
        }
      }
      else
      { printf ("Face List Must Be List Elements.\n");
        free (colors);
        fclose (infile);
        return (-12);
      }
    }
    else
    { printf ("Unneeded Element Found\n");
      for (item = 0; item < elements[elt].count; item++)
      { PL_record (infile, info.format, elt,
                   properties, info.nproperties, record);
      }
    }
  }
  fclose (infile);
  return (0);
}
