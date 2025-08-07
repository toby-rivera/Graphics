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
double cull_polygon = 0; 



int read_object(FILE *f, int onum) {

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

int draw_3d_polygon(double xp[], double yp[], double zp[], int q) {

  double xx[100], yy[100] ;
  double h = tan(halfangle * (M_PI / 180)) ;
  double window = window_size / 2 ;
  int i ;
  double a[3], b[3], n[3], e[3] ;
  double dot = 0;

//backface elimination  
  
	a[0] = xp[1] - xp[0] ; a[1] = yp[1] - yp[0] ; a[2] = zp[1] - zp[0] ;
	b[0] = xp[2] - xp[0] ; b[1] = yp[2] - yp[0] ; b[2] = zp[2] - zp[0] ;
	e[0] = 0 - xp[0] ; e[1] = 0 - yp[0] ; e[2] = 0 - zp[0] ;
	M3d_x_product(n, a, b) ;
	for (int i = 0; i < 3 ; i++) {
		dot = dot + (n[i]*e[i]) ;
	}
  
//translate xyz cords to x and y
  for (i = 0; i < q ; i++) {
    xx[i] = ((window / h) * (xp[i] / zp[i]) + window) ;
    yy[i] = ((window / h) * (yp[i] / zp[i]) + window) ;
  }
	
  G_rgb(1, 0.2, 0) ;
  if (cull_polygon && dot > 0) {G_polygon(xx, yy, q) ; }
  if (!cull_polygon && dot < 0) {G_polygon(xx, yy, q) ; }
  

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

    draw_3d_polygon(xp, yp, zp, q) ;

  }

  return 1 ;

}

int translate_object(int onum, double dx, double dy, double dz) {

  int i ;
  double m[4][4] ;
  M3d_make_translation(m, dx, dy, dz) ;

  return 1;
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
      cull_polygon = !cull_polygon;
    }
      
      xt = x[onum][numpoints[onum]];
  		yt = y[onum][numpoints[onum]];
  		zt = z[onum][numpoints[onum]];
  		cosine = cos(sign * radians) ;
  		sine = sin(sign * radians) ;
      
			//printf("%c %c\n", q, action);
     
    if ((q == 'x') && (action == 't')) {
      M3d_make_translation(V, sign * 1, 0, 0) ;
    } else if ((q == 'y') && (action == 't')) {
      M3d_make_translation(V, 0, sign * 1, 0) ;
    } else if ((q == 'z') && (action == 't')) {
      M3d_make_translation(V, 0, 0, sign * 1) ;
    } else if ((q == 'x') && (action == 'r')) {
    	
    	//printf("%d, %d\n", q, action);
      M3d_make_translation(V, -xt, -yt, -zt) ;
      M3d_make_x_rotation_cs(M1, cosine, sine) ;
      M3d_mat_mult(M1, M1, V);
      M3d_make_translation(M2, xt, yt, zt) ;
      M3d_mat_mult(V, M2, M1) ;
      
    } else if ((q == 'y') && (action == 'r')) {
    	
    	    	//printf("%d, %d\n", q, action);
      M3d_make_translation(V, -xt, -yt, -zt) ;
      M3d_make_y_rotation_cs(M1, cosine, sine) ;
      M3d_mat_mult(M1, M1, V) ;
      M3d_make_translation(M2, xt, yt, zt);
      M3d_mat_mult(V, M2, M1);
      
    } else if ((q == 'z') && (action == 'r')) {

    	//printf("%d, %d\n", q, action);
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
    //    draw_all_objects() ;
    draw_single_object(onum) ;
  }

}
