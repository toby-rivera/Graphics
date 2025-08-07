#include "FPToolkit.c"
#include "M2d_matrix_tools.c"


#define MAXOBJS 10
#define MAXPTS 1000
#define MAXPOLYS 10000

int numobjects ;
int numpoints[MAXOBJS] ;
double x[MAXOBJS][MAXPTS],y[MAXOBJS][MAXPTS] ;
int numpolys[MAXOBJS] ;
int psize[MAXOBJS][MAXPOLYS] ;
int con[MAXOBJS][MAXPOLYS][20] ;
double red[MAXOBJS][MAXPOLYS], grn[MAXOBJS][MAXPOLYS], blu[MAXOBJS][MAXPOLYS] ;



int read_object(FILE *f, int onum) {

  int i, j;
  
  fscanf(f, "%d", &numpoints[onum]) ;
  if (numpoints[onum] >= MAXPTS) {
    printf("Too many points.\n") ;
    exit(1) ;
  }
  for (int i=0 ; i<numpoints[onum] ; i++) {
    fscanf(f, "%lf %lf", &x[onum][i], &y[onum][i]) ;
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
  
  for (int i=0 ; i<numpolys[onum] ; i++) {
    fscanf(f, "%lf", &red[onum][i]) ;
    fscanf(f, "%lf", &grn[onum][i]) ;
    fscanf(f, "%lf", &blu[onum][i]) ;
  }
  
}



int draw_object(int onum) {

  G_rgb(1,1,1);
  G_clear();

  double xp[20], yp[20];
  int p;

  for (int i=0 ; i<numpolys[onum] ; i++) {
    for (int j=0 ; j<psize[onum][i] ; j++) {
      p = con[onum][i][j] ;
      xp[j] = x[onum][p] ;
      yp[j] = y[onum][p] ;
    }

    G_rgb(red[onum][i], grn[onum][i], blu[onum][i]) ;
    G_fill_polygon(xp, yp, psize[onum][i]) ;

  }

}


int rotate_object(int onum, double degrees) {
  
  double t = degrees*M_PI/180;
  
  for (int i=0 ; i<numpoints[onum] ; i++) {
    double temp = (x[onum][i]-400)*cos(t) - (y[onum][i]-400)*sin(t) + 400;
    y[onum][i]  = (x[onum][i]-400)*sin(t) + (y[onum][i]-400)*cos(t) + 400;
    x[onum][i]  = temp ;
  }
}



int main(int numFiles, char **file) {

  FILE *fin ;
  char fname[100] ;
  int onum = 0 ;
	int screen = 800;
  int i ;
  // SCAN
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
  // RESIZE AND CENTER
  
  for (int onum = 0 ; onum<=numobjects ; onum++) {
  	double minx = x[onum][0];
  	double miny = y[onum][0];
  	double maxx = x[onum][0];
  	double maxy = y[onum][0];
  	for (int i = 1 ; i < numpoints[onum] ; i++) {
  		if (minx > x[onum][i]) { minx = x[onum][i] ; }
  		if (miny > y[onum][i]) { miny = y[onum][i] ; }
  		if (maxx < x[onum][i]) { maxx = x[onum][i] ; }
  		if (maxy < y[onum][i]) { maxy = y[onum][i] ; }
  	}
  	
  	double midx = (minx + maxx)/2;
  	double midy = (miny + maxy)/2;
  	double square = 0;
  	double width = fabs(minx - maxx);
  	double height = fabs(miny - maxy);
  	
  	if (width >= height) { square = width; } else { square = height; }
  	
  	for (int i = 0 ; i < numpoints[onum] ; i++) {
  		x[onum][i] = x[onum][i] - midx;
  		y[onum][i] = y[onum][i] - midy;
  	} 
  	
  	double scale = 0.8*(screen/square);
  	
  	for (int i = 0 ; i < numpoints[onum] ; i++) {
  		x[onum][i] = x[onum][i]*scale;
  		y[onum][i] = y[onum][i]*scale;
  	}
  	
  	for (int i = 0 ; i < numpoints[onum] ; i++) {
  		x[onum][i] += screen/2;
  		y[onum][i] += screen/2;
  	}
  }
  
  // DRAW

  G_init_graphics(screen,screen) ;
  
  while (0 <= onum && onum <= numobjects) {
    draw_object(onum);
    int key = G_wait_key();

    if (key == 113) {  // 'q' key to quit
        break;
    } else if (key == 108) {  // '<' key for counterclockwise rotation
        rotate_object(onum, -10); // Rotate by -10 degrees
    } else if (key == 114) {  // '>' key for clockwise rotation
        rotate_object(onum, 10); // Rotate by 10 degrees
    } else if (key >= '0' && key <= '9') {  // Change object by pressing number keys
        onum = key - '0';
    }
}
}
