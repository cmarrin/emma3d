
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "plylibWin.h"

  static PL_STATUS_CODE decode (char *field, int type, uchar_t *data);

/*****************************************************************/
/** find_element - find the index for an element from the file  **/
/** in: element_name - name of element to find                  **/
/**     element - list of element descriptors                   **/
/**     nelement - number of element descriptors in element     **/
/** returns: index of element with element_name or < 0 if error **/
/*****************************************************************/

int PL_find_element (char *element_name, PL_ELEMENT *element, int nelement)
{
  int elt;

  for (elt = 0; elt < nelement; elt++)
  { if (strcmp (element_name, element[elt].name) == 0)
      return (elt);
  }
  return (-1);
}

/****************************************************************/
/** find_property - find the property with a given name        **/
/** in: element_number - element which owns property           **/
/**     property_name - name of property to find               **/
/**     property - list of property descriptors                **/
/**     nproperty - number of property descriptors in property **/
/** returns: index of named property or < 0 if error           **/
/****************************************************************/

int PL_find_property (int element_number, char *property_name,
                          PL_PROPERTY *property, int nproperty)
{
  int prop;

  for (prop = 0; prop < nproperty; prop++)
  { if (element_number == property[prop].element_number &&
        strcmp (property_name, property[prop].name) == 0)
      return (prop);
  }
  return (-1);
}

/*********************************************************************/
/** property_type - determine the type of a property from a keyword **/
/** in: name - name of data type for property                       **/
/** returns: type code for property                                 **/
/*********************************************************************/

PL_TYPE PL_property_type (char *name)
{
  int index;
  int ntypes;

  static PL_TYPE typelist [] =
  { PL_NULL, PL_CHAR, PL_UCHAR, PL_SHORT, PL_USHORT,
    PL_INT, PL_UINT, PL_LONG, PL_ULONG, PL_FLOAT, PL_DOUBLE };

  static char *namelist[] =
  { "null", "char", "uchar", "short", "ushort", 
    "int", "uint", "long", "ulong", "float", "double" };

  ntypes = sizeof (namelist) / sizeof (char *);
  for (index = 0; index < ntypes; index++)
  { if (strcmp (name, namelist[index]) == 0)
      return (typelist[index]);
  }
  return (PL_FAIL);
}

/**********************************************************/
/** sizeof_type - determine size of a given data type    **/
/** in: type - specified type to use in determining size **/
/** returns: size of given type or -1 if error           **/
/**********************************************************/

size_t PL_sizeof_type (int type)
{
  int index;
  int ntypes;

  static PL_TYPE typelist [] =
  { PL_NULL, PL_CHAR, PL_UCHAR, PL_SHORT, PL_USHORT,
    PL_INT, PL_UINT, PL_LONG, PL_ULONG, PL_FLOAT, PL_DOUBLE };

  static size_t size [] = { 0, sizeof (char) / sizeof (uchar_t),
                               sizeof (uchar_t) / sizeof (uchar_t),
                               sizeof (short), sizeof (ushort_t),
                               sizeof (int),   sizeof (uint_t),
                               sizeof (long),  sizeof (ulong_t),
                               sizeof (float), sizeof (double) };

  ntypes = sizeof (size) / sizeof (uchar_t);
  for (index = 0; index < ntypes; index++)
  { if (type == typelist[index])
      return (size[index]);
  }
  return (-1);
}

/***************************************************************/
/** read_header - read the header/descriptors from a ply file **/
/** in: infile - file handle to read from                     **/
/** out: info - info structure with general file info         **/
/**      elements - element descriptors from file             **/
/**      properties - property descriptors from file          **/
/** returns: ok or < 0 if error                               **/
/***************************************************************/

PL_STATUS_CODE PL_read_header (FILE *infile, PL_PLY_INFO *info,
                    PL_ELEMENT *elements, PL_PROPERTY *properties)
{
  int element_number;
  int element_size;
  int nparms;
  int npt;
  int nread;
  int poly;
  int property_number;
  int property_size;
  int result;
  int x, y, z;

  char buf [256];
  char *parms[PL_MAX_WORDS];
  char *status;


  /*  search header for elements and properties  */
  info->format = PL_NO_FORMAT;

  element_number = -1;
  property_number = 0;
  status = PL_get_line (buf, 255, infile);
  while (status != (char *) NULL && strncmp (buf, "end_header", 10) != 0)
  { nparms = PL_get_parms (PL_MAX_WORDS, buf, parms);
    if (strcmp (parms[0], "element") == 0)
    { element_number++;
      strcpy (elements[element_number].name, parms[1]);
      elements[element_number].first_property = property_number;
      elements[element_number].nproperties = 0;
      elements[element_number].size = 0;
      elements[element_number].count = atoi (parms[2]);
    }
    else if (strcmp (parms[0], "format") == 0)
    { if (strcmp (parms[1], "binary_big_endian") == 0)
      { printf ("Binary_big_endian Format\n");
        info->format = PL_BINARY_BE_FORMAT;
      }
      else if (strcmp (parms[1], "binary_little_endian") == 0)
      { printf ("Binary_little_endian Format\n");
        info->format = PL_BINARY_LE_FORMAT;
      }
      else if (strcmp (parms[1], "ascii") == 0)
      { printf ("ASCII format\n");
        info->format = PL_ASCII_FORMAT;
      }
      info->version = atof (parms[2]);
    }

    else if (strncmp (parms[0], "property", 8) == 0)
    { properties[property_number].element_number = element_number;
      properties[property_number].offset = elements[element_number].size;
      properties[property_number].index  = elements[element_number].nproperties;
      elements[element_number].nproperties++;
      if (strcmp (parms[1], "list") == 0)
      { properties[property_number].ctyp = PL_property_type(parms[2]);
        properties[property_number].type = PL_property_type(parms[3]);
        strcpy (properties[property_number].name, parms[4]);
        printf ("list: %s %s %s %s %s [%d,%d]\n",
                parms[0], parms[1], parms[2], parms[3], parms[4],
                properties[property_number].ctyp,
                properties[property_number].type);
      }
      else
      { properties[property_number].ctyp = PL_property_type ("null");
        properties[property_number].type = PL_property_type (parms[1]);
        strcpy (properties[property_number].name, parms[2]);
        property_size = PL_sizeof_type (properties[property_number].type);
        elements[element_number].size += property_size;
        printf ("non-list: %s %s %s [%d]\n",
                parms[0], parms[1], parms[2], property_size);
      }
      property_number++;
    }

    status = PL_get_line (buf, 255, infile);
  }
  element_number++;

  info->nelements = element_number;
  info->nproperties = property_number;
}

/*************************************************************************/
/** record - read in a ply record                                       **/
/** in: infile - file to read from                                      **/
/**     format - ascii or binary format type indicator                  **/
/**     element_number - index of element being read                    **/
/**     properties - property descriptor list                           **/
/**     nproperties - the number of property descriptors in properties  **/
/** out: buffer - buffer containing the next record                     **/
/** returns: ok or < 0 if error                                         **/
/*************************************************************************/

PL_STATUS_CODE PL_record (FILE *infile, PL_FORMAT format, int element_number,
                          PL_PROPERTY *properties, int nproperties,
                          uchar_t *buffer)
{
  PL_PROPERTY *prop;
  PL_STATUS_CODE result;

  int bindex = 0;
  int item;
  int nparms;
  int nread;
  int p;
  int parm;
  int property_size;
  int list_count;

  char text_buf [PL_MAX_LINE];
  char *parms [PL_MAX_WORDS];
  char *status;

  bindex = 0;
  if (format == PL_ASCII_FORMAT)
  { status = PL_get_line (text_buf, PL_MAX_LINE, infile);
    nparms = PL_get_parms (PL_MAX_WORDS, text_buf, parms);
    parm = 0;
    for (p = 0; p < nproperties; p++)
    { prop = &properties[p];
      if (prop->element_number == element_number)
      { if (prop->ctyp == PL_NULL)
        { /*  ASCII non-list format  */
          decode (parms[parm++], prop->type, &buffer[bindex]);
          bindex += PL_sizeof_type (prop->type);
        }
        else
        { /*  ASCII list format  */
          decode (parms[parm++], prop->type, &buffer[bindex]);
          list_count = PL_extract_integer (&buffer[bindex], prop->ctyp);
          bindex += PL_sizeof_type (prop->type);
          for (item = 0; item < list_count; item++)
          { decode (parms[parm++], prop->type, &buffer[bindex]);
            bindex += PL_sizeof_type (prop->type);
          }
        }
      }
    }
  }
  else if (format == PL_BINARY_BE_FORMAT)
  { for (p = 0; p < nproperties; p++)
    { prop = &properties[p];
      if (prop->element_number == element_number)
      { if (prop->ctyp == PL_NULL)
        { /*  Binary non-list format  */
          result = fread (&buffer[bindex], sizeof (uchar_t),
                          PL_sizeof_type (prop->type), infile);
          if (result < 0)
            return (result);
          else
            bindex += PL_sizeof_type (prop->type);
        }
        else
        { /*  Binary list format  */
          result = fread (&buffer[bindex], sizeof (uchar_t),
                          PL_sizeof_type (prop->ctyp), infile);
          if (result < 0)
            return (result);
          else
          { list_count = PL_extract_integer (&buffer[bindex], prop->ctyp);
            bindex += PL_sizeof_type (prop->ctyp);
          }
          for (item = 0; item < list_count; item++)
          { result = fread (&buffer[bindex], sizeof (uchar_t),
                           PL_sizeof_type (prop->type), infile);
            if (result < 0)
              return (result);
            else
              bindex += PL_sizeof_type (prop->type);
          }
        }
      }
    }
  }
  return (ePLok);
}


/*********************************************************/
/** PL_field - extract a single field from a record     **/
/** in: prop - property descriptor for field to extract **/
/**     record - record containing field to extract     **/
/** out: field: exact copy of field as stored in record **/
/** returns: ePLok if ok, else < 0                      **/
/*********************************************************/

PL_STATUS_CODE PL_field (PL_PROPERTY *prop, uchar_t *record, uchar_t *field, int ifFloat)
{
  int csize;
  int field_offset;
  int item;
  int list_count;
  int record_offset;
  int size;
  uchar_t tmp[4], temp;
  int i;

  record_offset = prop->offset;
  field_offset = 0;
  size = PL_sizeof_type (prop->type);
  if (prop->ctyp == PL_NULL) {
    if (ifFloat==0) {
      //memcpy (&field[field_offset], &record[record_offset+field_offset], size);
      memcpy (tmp,&record[record_offset+field_offset], size);
      temp = tmp[0];
      tmp[0] = tmp[3];
      tmp[3] = temp;
      temp = tmp[1];
      tmp[1] = tmp[2];
      tmp[2] = temp;      
      memcpy (&field[field_offset], tmp, size);
    }
    else 
      memcpy (&field[field_offset], &record[record_offset+field_offset], size);
  }
  else
  { csize = PL_sizeof_type (prop->ctyp);
    memcpy (&field[field_offset], &record[record_offset+field_offset], csize);
    field_offset += csize;
    list_count = PL_extract_integer (field, prop->ctyp);
    for (item = 0; item < list_count; item++)
    { 
      memcpy (&field[field_offset], &record[record_offset+field_offset], size);
      field_offset += size;
    }
  }
  return (ePLok);
} 

/*********************************************************************/
/** PL_extract_integer - extract an integer field value from record **/
/** in: binary record buffer                                        **/
/**     type - type of data stored in buffer                        **/
/** returns: integer value extracted from data field in buffer      **/
/*********************************************************************/

int PL_extract_integer (uchar_t *data, int type)
{
  char      cval;
  uchar_t  ucval;
  short     sval;
  ushort_t usval;
  int       ival;
  uint_t   uival;
  long      lval;
  ulong_t  ulval;
  float     fval;
  double    dval;

  uchar_t tmp[8], temp;
  switch (type)
  {
    case PL_NULL:
      return (0);
      break;
    case PL_CHAR:
      memcpy (&cval, data, sizeof (char));
      ival = cval;
      break;
    case PL_UCHAR:
      memcpy (&ucval, data, sizeof (uchar_t));
      ival = ucval;
      break;
    case PL_SHORT:
      memcpy(tmp, data, sizeof(short));
      temp = tmp[0];
      tmp[0] = tmp[1];
      tmp[1] = temp;
      memcpy(&sval, tmp, sizeof(short));
      //memcpy (&sval, data, sizeof (short));
      ival = sval;
      break;
    case PL_USHORT:
      memcpy(tmp, data, sizeof(ushort_t));
      temp = tmp[0];
      tmp[0] = tmp[1];
      tmp[1] = temp;
      memcpy(&usval, tmp, sizeof(ushort_t));
      //memcpy (&usval, data, sizeof (ushort_t));
      ival = usval;
      break;
    case PL_INT:
      memcpy(tmp, data, sizeof(int));
      temp = tmp[0];
      tmp[0] = tmp[3];
      tmp[3] = temp;
      temp = tmp[1];
      tmp[1] = tmp[2];
      tmp[2] = temp;
      memcpy(&ival, tmp, sizeof(int));
      //memcpy (&ival, data, sizeof (int));
      break;
    case PL_UINT:
      memcpy(tmp, data, sizeof(uint_t));
      temp = tmp[0];
      tmp[0] = tmp[3];
      tmp[3] = temp;
      temp = tmp[1];
      tmp[1] = tmp[2];
      tmp[2] = temp;
      memcpy(&uival, tmp, sizeof(uint_t));
      //memcpy (&uival, data, sizeof (uint_t));
      ival = uival;
      break;
    case PL_LONG:
      memcpy(tmp, data, sizeof(long));
      temp = tmp[0];
      tmp[0] = tmp[3];
      tmp[3] = temp;
      temp = tmp[1];
      tmp[1] = tmp[2];
      tmp[2] = temp;
      memcpy(&lval, tmp, sizeof(long));
      //memcpy (&lval, data, sizeof (long));
      ival = lval;
      break;
    case PL_ULONG:
      memcpy(tmp, data, sizeof(ulong_t));
      temp = tmp[0];
      tmp[0] = tmp[3];
      tmp[3] = temp;
      temp = tmp[1];
      tmp[1] = tmp[2];
      tmp[2] = temp;
      memcpy(&ulval, tmp, sizeof(ulong_t));
      //memcpy (&ulval, data, sizeof (ulong_t));
      ival = ulval;
      break;
    case PL_FLOAT:
      memcpy(tmp, data, sizeof(float));
      temp = tmp[0];
      tmp[0] = tmp[3];
      tmp[3] = temp;
      temp = tmp[1];
      tmp[1] = tmp[2];
      tmp[2] = temp;
      memcpy(&fval, tmp, sizeof(float));
      //memcpy (&fval, data, sizeof (float));
      ival = (int) (fval + 0.5);
      break;
    case PL_DOUBLE:
      memcpy(tmp, data, sizeof(double));
      temp = tmp[0];
      tmp[0] = tmp[7];
      tmp[7] = temp;
      temp = tmp[1];
      tmp[1] = tmp[6];
      tmp[6] = temp;
      temp = tmp[2];
      tmp[2] = tmp[5];
      tmp[5] = temp;
      temp = tmp[3];
      tmp[3] = tmp[4];
      tmp[4] = temp;
      memcpy(&dval, tmp, sizeof(double));
      //memcpy (&dval, data, sizeof (double));
      ival = (int) (dval + 0.5);
      break;
    default:
      return (0);
  }

  return (ival);
}

/*************************************************************************/
/** get_parms - separate a string of parameters into individual strings **/
/** in: nparms - number of parameters to search for                     **/
/**     string - string of parameters separated by spaces               **/
/** out: parms - address of each parameter within original string       **/
/** returns: number of non-null parameters actually found               **/
/** note: 1st space between each param in string is replaced with NUL/0 **/
/**       (original string is destroyed/chopped up)                     **/
/**       recognizes space and tab as delimiters, nul and lf as eos     **/
/*************************************************************************/

int PL_get_parms (int nparms, char *string, char *parms [])
{
  int parm, nfound;

  char *s = string;

  nfound = 0;
  for (parm = 0; parm < nparms; parm++)
  { while (*s == ' ' || *s == '\t' || *s == '\n')
      s++;
    parms [parm] = s;
    while ((*s) && (*s != ' ' && *s != '\t' && *s != '\n'))
      s++;
    if (*s)
      *s++ = 0;
    if (strlen (parms[parm]) > 0)
      nfound = parm + 1;
  }
  return (nfound);
}

/***************************************************************************/
/** get_line - get a text line without the trailing newline left by fgets **/
/** in: len - maximum length of line                                      **/
/**     file - open file to get text line from                            **/
/** out: string - text line from file with newline or other ctrl removed  **/
/** returns: string address or NULL if no line read                       **/
/** note: the interface is identical to fgets except for the gone newline **/
/***************************************************************************/

char *PL_get_line (char *string, int len, FILE *file)
{
  int newlen;
  char *result;

  result = fgets (string, len, file);
  if (result == NULL)
    return (result);
  newlen = strlen (string);
  while (newlen > 0 && !isprint (string[newlen-1]))
  { newlen--;
    string[newlen] = 0;
  }
  return (string);
}

/*************************************************************/
/** decode - convert text string into appropriate data type **/
/** in: field - text string to decode into data             **/
/**     type - type of data field to be decoded             **/
/** out: data - data read from file (and converted)         **/
/** returns: ok or < 0 if error                             **/
/*************************************************************/

static PL_STATUS_CODE decode (char *field, int type, uchar_t *data)
{
  short     sval;
  ushort_t usval;
  char      cval;
  uchar_t  ucval;

  switch (type)
  {
    case PL_NULL:
      return (ePLbad_type);
      break;
    case PL_CHAR:
      sscanf (field, "%hd", &sval);
      cval = sval & 0xFF;
      memcpy (data, &cval, sizeof (char));
      break;
    case PL_UCHAR:
      sscanf (field, "%hu", &usval);
      ucval = usval & 0xFF;
      memcpy (data, &ucval, sizeof (uchar_t));
      break;
    case PL_SHORT:
      sscanf (field, "%hd", data);
      break;
    case PL_USHORT:
      sscanf (field, "%hu", data);
      break;
    case PL_INT:
      sscanf (field, "%d", data);
      break;
    case PL_UINT:
      sscanf (field, "%u", data);
      break;
    case PL_LONG:
      sscanf (field, "%ld", data);
      break;
    case PL_ULONG:
      sscanf (field, "%lu", data);
      break;
    case PL_FLOAT:
      sscanf (field, "%f", data);
      break;
    case PL_DOUBLE:
      sscanf (field, "%lf", data);
      break;
    default:
      return (ePLbad_type);
  }
  return (ePLok);
}

/*************************************************************************/

