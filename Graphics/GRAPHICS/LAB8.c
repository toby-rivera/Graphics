#include "FPToolkit.c"
#include "M3d_matrix_tools.c"


#define MAXOBJS 10
#define MAXPTS 60000
#define MAXPOLYS 60000

int numobjects ;
int numpoints[MAXOBJS] ;
int numpolys[MAXOBJS] ;
double x[MAXOBJS][MAXPTS],y[MAXOBJS][MAXPTS], z[MAXOBJS][MAXPTS] ;
int psize[MAXOBJS][MAXPOLYS] ;
int con[MAXOBJS][MAXPOLYS][20] ;
//double red[MAXOBJS][MAXPOLYS], grn[MAXOBJS][MAXPOLYS], blu[MAXOBJS][MAXPOLYS] ;
int halfangle = 45 ;
double window_size = 800 ;
int cull_direction[MAXOBJS];


void read_object(FILE *f, int onum) {

  int i, j;
  
  fscanf(f, "%d", &numpoints[onum]) ;
  if (numpoints[onum] >= MAXPTS) {
    printf("Too many points.\n") ;
    exit(1) ;
  }
  for (int i=0 ; i<numpoints[onum] ; i++) {
    fscanf(f, "%lf %lf %lf", &x[onum][i], &y[onum][i], &z[onum][i]) ;
  }
  
  fscanf(f, "%d", &numpolys[onum]) ;
  if (numpolys[onum] > MAXPOLYS) {
    printf("Too many polygons.\n") ;
    exit(1) ;
  }
  for (int i=0 ; i<numpolys[onum] ; i++) {
    fscanf(f, "%d", &psize[onum][i]) ;
    for (int j=0 ; j<psize[onum][i] ; j++) {
      fscanf(f, "%d", &con[onum][i][j]) ;
    }
  }
}

int draw_3d_polygon(double xp[], double yp[], double zp[], int q, int onum, double intensity) {

  double xx[100], yy[100] ;
  double h = tan(halfangle * (M_PI / 180)) ;
  double window = window_size / 2 ;
  int i ;

  for (i = 0; i < q ; i++) {
    xx[i] = ((window / h) * (xp[i] / zp[i]) + window) ;
    yy[i] = ((window / h) * (yp[i] / zp[i]) + window) ;
  }

	if (onum == 0) { G_rgb(1 * intensity, 0.2 * intensity, 0 * intensity) ; }
	if (onum == 1) { G_rgb(0.2 * intensity, 1 * intensity, 1 * intensity) ;}
	if (onum == 2) { G_rgb(1 * intensity, 0 * intensity, 1 * intensity) ;}
	if (onum == 3) { G_rgb(1 * intensity, 0.2 * intensity, 1 * intensity) ;}
	if (onum == 4) { G_rgb(0.9 * intensity, 0.3 * intensity, 0.7 * intensity) ;}
  G_fill_polygon(xx, yy, q) ;
  //G_rgb(0, 0, 0) ;
  //G_polygon(xx, yy, q);

  return 1 ;
}

int draw_single_object(int onum) {
  
  double xp[100], yp[100], zp[100];
  int p, q;
  
  for (int i=0 ; i<numpolys[onum] ; i++) {
    q = psize[onum][i] ;

    for (int j=0 ; j<psize[onum][i] ; j++) {
      p = con[onum][i][j] ;
      xp[j] = x[onum][p] ;
      yp[j] = y[onum][p] ;
      zp[j] = z[onum][p] ;
    }

    draw_3d_polygon(xp, yp, zp, q, onum, 1) ;

  }

  return 1 ;

}

int translate_object(int onum, double dx, double dy, double dz) {

  int i ;
  double m[4][4] ;
  M3d_make_translation(m, dx, dy, dz) ;

  return 1;
}

double light_model(double xp[], double yp[], double zp[], int onum) {
    double n[3], N[3], l[3], r[3], e[3], L[3], R[3], E[3];
    double v1[3], v2[3];
    int lx, ly, lz ;
    double dotNL, magL, magN, magE, cosA, cosB, intensity;
    int i;

    if (cull_direction[onum]) {
      lx = 100, ly = 200, lz = 0;
    } else if (!cull_direction[onum]) {
      lx = -100, ly = -200, lz = 0;
    }

    // Vector calculations
    v1[0] = xp[1] - xp[0];
    v1[1] = yp[1] - yp[0];
    v1[2] = zp[1] - zp[0];

    v2[0] = xp[2] - xp[0];
    v2[1] = yp[2] - yp[0];
    v2[2] = zp[2] - zp[0];

    M3d_x_product(n, v1, v2);

    l[0] = lx - xp[0];
    l[1] = ly - yp[0];
    l[2] = lz - zp[0];

    e[0] = -xp[0];
    e[1] = -yp[0];
    e[2] = -zp[0];

    // Magnitudes
    magL = sqrt(l[0] * l[0] + l[1] * l[1] + l[2] * l[2]);
    magN = sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
    magE = sqrt(e[0] * e[0] + e[1] * e[1] + e[2] * e[2]);

    // Unit vectors
    for (i = 0; i < 3; i++) {
        L[i] = l[i] / magL;
        N[i] = n[i] / magN;
        E[i] = e[i] / magE;
    }

    // Dot products
    dotNL = N[0] * L[0] + N[1] * L[1] + N[2] * L[2];
    dotNL = fmax(0, fmin(1, dotNL));


    for (i = 0; i < 3; i++) {
        R[i] = 2 * dotNL * N[i] - L[i];
    }

    cosA = dotNL;
    cosB = E[0] * R[0] + E[1] * R[1] + E[2] * R[2];
    cosB = fmax(0, fmin(1, cosB));

    // Intensity calculation
    intensity = 0.3 + 0.4 * cosA + 0.4 * pow(cosB, 50);
    return intensity;
}

typedef
struct {
  int objnum ;
  int polynum ;
  double dist ;
}
THING ;

int compare (const void *p, const void *q)
{
  THING *a, *b ;

  a = (THING*)p ;
  b = (THING*)q ;

  if  (((*a).dist) < ((*b).dist)) return -1 ;
  else if (((*a).dist) > ((*b).dist)) return 1 ;
  else return 0 ;
}

THING thing[99999] ;
void draw_all_objects() {
  double xp, yp, zp ;
  int k = 0;
  for (int i = 0; i < numobjects; i++) {
    double dist = 0;
    xp = 0; yp = 0; zp = 0 ;
    for (int j = 0; j < numpolys[i]; j++) {
      xp = x[i][con[i][j][1]] ;
      yp = y[i][con[i][j][1]] ;
      zp = z[i][con[i][j][1]] ;
      
      dist = sqrt(xp * xp + yp * yp + zp * zp) ;
      
      thing[k].objnum = i ;
      thing[k].polynum = j ;
      thing[k].dist = dist ;
      k++ ;
    
    }
  }
      
  qsort(thing, k, sizeof(THING), compare) ;
  
  double px[MAXPTS] ;
  double py[MAXPTS] ;
  double pz[MAXPTS] ;
	int h ;
  int points = 0;
  int onum, pnum ;
  double intensity ;
	
	
  for (int i = k - 1 ; i >= 0 ; i--) {
  	onum = thing[i].objnum ;
  	pnum = thing[i].polynum ;
  	points = 0 ;
    for (int j = 0 ; j < psize[onum][pnum] ; j++) {
    	h = con[onum][pnum][j] ;
      px[j] = x[onum][h] ;
      py[j] = y[onum][h] ;
      pz[j] = z[onum][h] ;
      points++ ;
    }
    intensity = light_model(px, py, pz, onum) ;
    //printf("%lf\n", intensity) ;
    draw_3d_polygon(px, py, pz, points, onum, intensity) ;
  }
}


int main(int numFiles, char **file) {

  FILE *fin ;
  char fname[100] ;
  int sign = 1 ;
  int action = 't';
  int onum = 0 ;
  int q, k, i ;
  double V[4][4], M1[4][4], M2[4][4];
  double xt, yt, zt, cosine, sine ;
  double radians = (M_PI/180) * 4  ;
  //int rotation_speed = 10 ;




  if (numFiles - 2 > 2) {
    numobjects = numFiles - 2 ;
  } else {
    numobjects = numFiles ;
  }

  if (numobjects > MAXOBJS) {
    exit(0) ;
  }

  for (i = 1; i < numFiles; i++) {
    fin = fopen(file[i], "r") ;
    if (fin == NULL) {
      printf("'%s\n' DOES NOT EXIST :(", file[i]) ;
      exit(0) ;
    }
    read_object(fin, i - 1) ;
  }

  G_init_graphics(window_size, window_size) ;
  G_rgb(0,0,0) ;
  G_clear() ;
  draw_single_object(0);
      
  while (1) {

    M3d_make_identity (V) ;


    q = G_wait_key() ;
    
    if (q == 'q') {
      exit(0) ;

    } else if (q == 'c') {
      sign = -sign ;

    } else if (q == 't') {
      action = q ;

    } else if (q == 'r') {
      action = q ;

    } else if (('0' <= q) && (q <= '9')) {
      k = q - '0' ;  
      if (k < numobjects) { onum = k ; }
     
     } else if (q == 'w') {
      cull_direction[onum] = !cull_direction[onum] ;
      }
      
      xt = x[onum][numpoints[onum]];
      yt = y[onum][numpoints[onum]];
      zt = z[onum][numpoints[onum]];
      cosine = cos(sign * radians) ;
      sine = sin(sign * radians) ;
      
      printf("%c %c\n", q, action);
     
    if ((q == 'x') && (action == 't')) {
      M3d_make_translation(V, sign * 1, 0, 0) ;
    } else if ((q == 'y') && (action == 't')) {
      M3d_make_translation(V, 0, sign * 1, 0) ;
    } else if ((q == 'z') && (action == 't')) {
      M3d_make_translation(V, 0, 0, sign * 1) ;
    } else if ((q == 'x') && (action == 'r')) {
      
      printf("%d, %d\n", q, action);
      M3d_make_translation(V, -xt, -yt, -zt) ;
      M3d_make_x_rotation_cs(M1, cosine, sine) ;
      M3d_mat_mult(M1, M1, V);
      M3d_make_translation(M2, xt, yt, zt) ;
      M3d_mat_mult(V, M2, M1) ;
      
    } else if ((q == 'y') && (action == 'r')) {
      
            printf("%d, %d\n", q, action);
      M3d_make_translation(V, -xt, -yt, -zt) ;
      M3d_make_y_rotation_cs(M1, cosine, sine) ;
      M3d_mat_mult(M1, M1, V) ;
      M3d_make_translation(M2, xt, yt, zt);
      M3d_mat_mult(V, M2, M1);
      
    } else if ((q == 'z') && (action == 'r')) {

      printf("%d, %d\n", q, action);
      M3d_make_translation(V, -xt, -yt, -zt) ;
      M3d_make_z_rotation_cs(M1, cosine, sine) ;
      M3d_mat_mult(M1, M1, V) ;
      M3d_make_translation(M2, xt, yt, zt);
      M3d_mat_mult(V, M2, M1);
      
    } else {
      printf("no action\n") ;
    }

    M3d_mat_mult_points (x[onum],y[onum],z[onum],  V,
       x[onum],y[onum],z[onum],numpoints[onum]+1) ;
      // the numpoints[onum]+1 is because we have stored the center
      // of the object at the arrays' end

    G_rgb(0,0,0) ; 
    G_clear() ;
    G_rgb(0,0,1) ;
    draw_all_objects() ;
    //draw_single_object(onum) ;
  }

}

	

