
#ifndef _PLYLIB_H_
#define _PLYLIB_H_

#include <sys/types.h>

#ifndef XYZ
#define X   0
#define Y   1
#define Z   2
#define XYZ 3
#endif

#define PL_MAX_WORDS      16
#define PL_MAX_ELEMENTS   16
#define PL_MAX_PROPERTIES 64
#define PL_MAX_NAME_SIZE  32
#define PL_MAX_LINE      256
#define PL_MAX_RECORD   4096

#define DEFAULT_CONVERT_FACTOR 1000.0
typedef unsigned char uchar_t;
typedef unsigned long ulong_t;
typedef unsigned short ushort_t;
typedef unsigned int uint_t;
  typedef enum
  { PL_NULL, PL_CHAR, PL_UCHAR, PL_SHORT, PL_USHORT,
    PL_INT, PL_UINT, PL_LONG, PL_ULONG, PL_FLOAT, PL_DOUBLE, PL_FAIL
   } PL_TYPE;

  typedef enum
  { PL_NO_FORMAT, PL_ASCII_FORMAT, PL_BINARY_BE_FORMAT, PL_BINARY_LE_FORMAT
  } PL_FORMAT;

  typedef enum
  { ePLok = 0,
    ePLopen_failed,
    ePLread_failed,
    ePLnot_supported,
    ePLbad_type
  } PL_STATUS_CODE;

  typedef struct
  { char name[PL_MAX_NAME_SIZE];
    int first_property;
    int nproperties;
    int size;
    long count;
  } PL_ELEMENT;

  typedef struct
  { char name[PL_MAX_NAME_SIZE];
    int element_number;
    int index;
    int offset;
    int type;
    int ctyp;
  } PL_PROPERTY;

  typedef struct
  { PL_FORMAT format;
    float version;
    int nelements;
    int nproperties;
  } PL_PLY_INFO;

  extern int PL_find_element (char *element_name,
                           PL_ELEMENT *element, int nelement);
  extern int PL_find_property (int element_number, char *property_name,
                            PL_PROPERTY *property, int nproperty);
  extern PL_TYPE PL_property_type (char *name);
  size_t PL_sizeof_type (int type);
  extern int PL_extract_integer (uchar_t *data, int type);
  extern PL_STATUS_CODE PL_read_header (FILE *infile, PL_PLY_INFO *info,
                        PL_ELEMENT *elements, PL_PROPERTY *properties);
  extern PL_STATUS_CODE PL_record (FILE *infile, PL_FORMAT format,
                        int element_number,
                        PL_PROPERTY *properties, int nproperties,
                        uchar_t *buffer);
  PL_STATUS_CODE PL_field (PL_PROPERTY *prop, uchar_t *record, uchar_t *field, int ifFloat);
  int PL_extract_integer (uchar_t *data, int type);
  extern int PL_get_parms (int nparms, char *string, char *parms []);
  extern char *PL_get_line (char *buf, int size, FILE *work);

#endif

/*  end of plyfile.h  */

