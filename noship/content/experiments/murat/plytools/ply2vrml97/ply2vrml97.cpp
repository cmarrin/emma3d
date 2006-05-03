/*

Convert a PLY file to a VRML97 file.

Greg Turk and Martin Aumueller

-----------------------------------------------------------------------

Copyright (c) 1998 Georgia Institute of Technology.  All rights reserved.   
  
Permission to use, copy, modify and distribute this software and its   
documentation for any purpose is hereby granted without fee, provided   
that the above copyright notice and this permission notice appear in   
all copies of this software and that you do not sell the software.   
  
THE SOFTWARE IS PROVIDED "AS IS" AND WITHOUT WARRANTY OF ANY KIND,   
EXPRESS, IMPLIED OR OTHERWISE, INCLUDING WITHOUT LIMITATION, ANY   
WARRANTY OF MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE.   

*/


#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include "ply.h"

#include <map>
#include <vector>


using namespace std;

int faces_per_shape = INT_MAX;

void read_file (void);
void write_vrml97 (void);

/* vertex and face definitions for a polygonal object */

typedef struct Vertex
{
  float x, y, z;
  float r, g, b;
  float nx, ny, nz;
  void *other_props;		/* other properties */
}
Vertex;

typedef struct Face
{
  unsigned char nverts;		/* number of vertex indices in list */
  int *verts;			/* vertex index list */
  void *other_props;		/* other properties */
}
Face;

char *elem_names[] = {		/* list of the elements in the object */
  "vertex", "face"
};

PlyProperty vert_props[] = {	/* list of property information for a vertex */
  {"x", Float32, Float32, offsetof (Vertex, x), 0, 0, 0, 0},
  {"y", Float32, Float32, offsetof (Vertex, y), 0, 0, 0, 0},
  {"z", Float32, Float32, offsetof (Vertex, z), 0, 0, 0, 0},
  {"r", Float32, Float32, offsetof (Vertex, r), 0, 0, 0, 0},
  {"g", Float32, Float32, offsetof (Vertex, g), 0, 0, 0, 0},
  {"b", Float32, Float32, offsetof (Vertex, b), 0, 0, 0, 0},
  {"nx", Float32, Float32, offsetof (Vertex, nx), 0, 0, 0, 0},
  {"ny", Float32, Float32, offsetof (Vertex, ny), 0, 0, 0, 0},
  {"nz", Float32, Float32, offsetof (Vertex, nz), 0, 0, 0, 0},
};

PlyProperty face_props[] = {	/* list of property information for a face */
  {"vertex_indices", Int32, Int32, offsetof (Face, verts),
   1, Uint8, Uint8, offsetof (Face, nverts)},
};


/*** the PLY object ***/

static int nverts, nfaces;
static Vertex **vlist;
static Face **flist;

static bool no_header = false;
static bool split = false;
static bool colorize = false;

static PlyOtherProp *vert_other, *face_other;

static int per_vertex_color = 0;
static int has_normals = 0;

void usage (char *progname);

/******************************************************************************
Main program.
******************************************************************************/

int
main (int argc, char *argv[])
{
  char *s;
  char *progname;

  progname = argv[0];

  while (--argc > 0 && (*++argv)[0] == '-')
    {
      for (s = argv[0] + 1; *s; s++)
	switch (*s)
	  {
	  case 'h':
	    no_header = true;
	    break;
	  case 'c':
	    colorize = true;
	    break;
	  case 's':
	    split = true;
	    faces_per_shape = 10000;
	    break;
	  default:
	    usage (progname);
	    exit (-1);
	    break;
	  }
    }

  read_file ();
  write_vrml97 ();
}


/******************************************************************************
Print out usage information.
******************************************************************************/

void
usage (char *progname)
{
  fprintf (stderr, "usage: %s [-h] [-c] [-s]  <in.ply >out.wrl\n", progname);
  fprintf (stderr, "\t-s split into several shape nodes\n");
  fprintf (stderr, "\t-c colourize distinct parts differently\n");
  fprintf (stderr, "\t-h omit VRML header\n");
}


/******************************************************************************
Read in the PLY file from standard in.
******************************************************************************/

void
read_file (void)
{
  int i, j;
  int elem_count;
  char *elem_name;
  PlyFile *in_ply;

  /*** Read in the original PLY object ***/

  in_ply = read_ply (stdin);

  for (i = 0; i < in_ply->num_elem_types; i++)
    {

      /* prepare to read the i'th list of elements */
      elem_name = setup_element_read_ply (in_ply, i, &elem_count);

      if (equal_strings ("vertex", elem_name))
	{

	  /* create a vertex list to hold all the vertices */
	  vlist = (Vertex **) malloc (sizeof (Vertex *) * elem_count);
	  nverts = elem_count;

	  /* set up for getting vertex elements */

	  setup_property_ply (in_ply, &vert_props[0]);
	  setup_property_ply (in_ply, &vert_props[1]);
	  setup_property_ply (in_ply, &vert_props[2]);

	  for (j = 0; j < in_ply->elems[i]->nprops; j++)
	    {
	      PlyProperty *prop;
	      prop = in_ply->elems[i]->props[j];
	      if (equal_strings ("r", prop->name))
		{
		  setup_property_ply (in_ply, &vert_props[3]);
		  per_vertex_color = 1;
		}
	      if (equal_strings ("g", prop->name))
		{
		  setup_property_ply (in_ply, &vert_props[4]);
		  per_vertex_color = 1;
		}
	      if (equal_strings ("b", prop->name))
		{
		  setup_property_ply (in_ply, &vert_props[5]);
		  per_vertex_color = 1;
		}
	      if (equal_strings ("nx", prop->name))
		{
		  setup_property_ply (in_ply, &vert_props[6]);
		  has_normals = 1;
		}
	      if (equal_strings ("ny", prop->name))
		{
		  setup_property_ply (in_ply, &vert_props[7]);
		  has_normals = 1;
		}
	      if (equal_strings ("nz", prop->name))
		{
		  setup_property_ply (in_ply, &vert_props[8]);
		  has_normals = 1;
		}
	    }

	  vert_other = get_other_properties_ply (in_ply,
						 offsetof (Vertex,
							   other_props));

	  /* grab all the vertex elements */
	  for (j = 0; j < elem_count; j++)
	    {
	      vlist[j] = (Vertex *) malloc (sizeof (Vertex));
	      vlist[j]->r = 1;
	      vlist[j]->g = 1;
	      vlist[j]->b = 1;
	      get_element_ply (in_ply, (void *) vlist[j]);
	    }
	}
      else if (equal_strings ("face", elem_name))
	{

	  /* create a list to hold all the face elements */
	  flist = (Face **) malloc (sizeof (Face *) * elem_count);
	  nfaces = elem_count;

	  /* set up for getting face elements */

	  setup_property_ply (in_ply, &face_props[0]);
	  face_other = get_other_properties_ply (in_ply,
						 offsetof (Face,
							   other_props));

	  /* grab all the face elements */
	  for (j = 0; j < elem_count; j++)
	    {
	      flist[j] = (Face *) malloc (sizeof (Face));
	      get_element_ply (in_ply, (void *) flist[j]);
	    }
	}
      else
	get_other_element_ply (in_ply);
    }

  close_ply (in_ply);
  free_ply (in_ply);
}


static int indent = 0;
#ifdef __GNUC__
#define iprintf(format, arg...) do{ for(int indent_counter=0; indent_counter<indent; indent_counter++) printf("  "); printf(format, ##arg); }while(0)
#else
#define iprintf printf
#endif

void
vrml97_header (void)
{
  iprintf ("#VRML V2.0 utf8\n");
  iprintf ("\n");
}

void
vrml97_navigationinfo (void)
{
  iprintf ("NavigationInfo {\n");
  indent++;
  iprintf ("type \"EXAMINE\"\n");
  indent--;
  iprintf ("}\n");
}

void
vrml97_shape_begin (int vertex)
{
  int shape = vertex / faces_per_shape;
  int r = shape % 2;
  int g = (shape % 4) / 2;
  int b = (shape % 8) / 4;

  if (0 == r && 0 == g && 0 == b)
    {
      r = g = b = 1;
    }
  if (!colorize)
    r = g = b = 1;
  iprintf ("Shape {\n");
  indent++;
  iprintf
    ("appearance Appearance { material Material { diffuseColor %d %d %d } }\n",
     r, g, b);
}

void
vrml97_shape_end (void)
{
  indent--;
  iprintf ("} # Shape\n");
}

void
vrml97_indexedfaceset_begin (void)
{
  iprintf ("geometry IndexedFaceSet {\n");
  indent++;
}

void
vrml97_indexedfaceset_end (void)
{
  iprintf ("creaseAngle 0.0\n");
  iprintf ("ccw TRUE\n");
  iprintf ("convex TRUE\n");
  iprintf ("solid TRUE\n");
  indent--;
  iprintf ("} # geometry IndexedFaceSet\n");
}

void
vrml97_coord_begin (void)
{
  iprintf ("coord Coordinate {\n");
  indent++;
  iprintf ("point [\n");
  indent++;
}

void
vrml97_coord_end (void)
{
  indent--;
  iprintf ("] # point\n");
  indent--;
  iprintf ("} # Coordinate\n");
}

void
vrml97_coordindex_begin (void)
{
  iprintf ("coordIndex [\n");
  indent++;
}

void
vrml97_coordindex_end (void)
{
  indent--;
  iprintf ("] # coordIndex\n");
}

void
vrml97_normal_begin (void)
{
  iprintf ("normal Normal {\n");
  indent++;
  iprintf ("vector [\n");
  indent++;
}

void
vrml97_normal_end (void)
{
  indent--;
  iprintf ("] # vector\n");
  indent--;
  iprintf ("} # Normal\n");
}

void
vrml97_group_begin (void)
{
  iprintf ("Group {\n");
  indent++;
  iprintf ("children [\n");
  indent++;
}

void
vrml97_group_end (void)
{
  indent--;
  iprintf ("] # children \n");
  indent--;
  iprintf ("} # Group\n");
}


/******************************************************************************
Write out a VRML97 file
******************************************************************************/

void
write_vrml97 (void)
{
  typedef map < int, int >VertexMap;
  VertexMap vmap;
  vector < int >vind;

  if (!no_header)
    {
      vrml97_header ();
      vrml97_navigationinfo ();

      if (split)
	vrml97_group_begin ();
    }
  int vcount = 0;
  for (int n = 0; n < nfaces; n++)
    {
      if (n % faces_per_shape == 0)
	{
	  vrml97_shape_begin (n);
	  vrml97_indexedfaceset_begin ();

	  vrml97_coord_begin ();

	  vcount = 0;
	}

      for (int i = 0; i < flist[n]->nverts; i++)
	{
	  int v = flist[n]->verts[i];
	  VertexMap::iterator it = vmap.find (v);
	  if (vmap.end () == it)
	    {
	      iprintf ("%g %g %g,\n", vlist[v]->x, vlist[v]->y, vlist[v]->z);
	      vind.push_back (v);
	      vmap[v] = vcount++;
	    }
	}

      if (n % faces_per_shape == faces_per_shape - 1 || n == nfaces - 1)
	{
	  vrml97_coord_end ();

	  if (has_normals)
	    {
	      vrml97_normal_begin ();
	      for (int i = 0; i < vcount; i++)
		{
		  iprintf ("%g %g %g,\n",
			   vlist[vind[i]]->nx, vlist[vind[i]]->ny,
			   vlist[vind[i]]->nz);
		}
	      vrml97_normal_end ();
	    }

	  vrml97_coordindex_begin ();
	  for (int i = (n / faces_per_shape) * faces_per_shape;
	       i < ((n / faces_per_shape) + 1) * faces_per_shape
	       && i < nfaces; i++)
	    {
	      iprintf ("");
	      for (int j = 0; j < flist[i]->nverts; j++)
		{
		  printf ("%d,", vmap[flist[i]->verts[j]]);
		}
	      printf ("-1,\n");

	    }
	  vrml97_coordindex_end ();

	  vrml97_indexedfaceset_end ();
	  vrml97_shape_end ();

	  vind.clear ();
	  vmap.clear ();
	}
    }
  if (!no_header)
    if (split)
      vrml97_group_end ();
}
