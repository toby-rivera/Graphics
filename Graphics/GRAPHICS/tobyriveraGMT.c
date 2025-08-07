#include "FPToolkit.c"
#include "M2d_matrix_tools.c"

// Run the program, jetmat.exec, by typing  ./jetmat.exec

// By continually holding down on a key, you will see a movie.
// Your task is to duplicate this program.

// Notice that the jet keeps moving until the user types the 'q' key,
// and then the program terminates.  Also notice that the program
// prints the number of each frame that is displayed.

// With each key-press, the jet moves 2 units (each pixel is 1 unit by 1 unit).

// You must move the jet by only using matrix operations-NOT procedurally.

// For full credit, compute any 3x3 matrices you need BEFORE the loop
// that displays the movie.  An efficient solution does not need
// to perpetually rebuild them with each new scene.


//jet
double jx[5] = {0, 40, 35, 10,  0} ;
double jy[5] = {0,  0,  8,  8, 15} ;


int main()
{

  G_init_graphics(800,800) ;


  G_rgb(0,0,0) ;  G_clear() ;
  G_rgb(0,0,1) ;  G_fill_polygon(jx,jy,5) ;
  G_rgb(1,1,0) ;  G_draw_string("any key to continue", 250,10) ;
  G_rgb(1,0,1) ;  G_line(0,500,500,0) ;
	int frame = 0;
  double shift_matrix[3][3];
  double rotate_matrix[3][3];
  double scale_matrix[3][3];
  double setup_matrix[3][3];
  double flip_matrix[3][3];
  double rotation = -M_PI/4;
	
	// initialize
	M2d_make_rotation(rotate_matrix, rotation);
	M2d_make_translation(shift_matrix, 0, 500);

	M2d_make_identity(setup_matrix);
	M2d_mat_mult(setup_matrix, rotate_matrix, setup_matrix);
	M2d_mat_mult(setup_matrix, shift_matrix, setup_matrix);
	M2d_mat_mult_points(jx, jy, setup_matrix, jx, jy, 5);	
	
	M2d_make_translation(shift_matrix, 2, -2);
	
	//flip
	double fshift_matrix[3][3];
	double frotate_matrix[3][3];
	double fscale_matrix[3][3];
	double fshift_matrix_back[3][3];
	M2d_make_translation(fshift_matrix, -frame*2, -(500 - (frame*2)));
	M2d_make_rotation(frotate_matrix, M_PI/2);
	M2d_make_scaling(fscale_matrix, 1, -1);
	M2d_make_translation(fshift_matrix_back, frame*2, 500 - (frame*2));
	
	M2d_make_identity(flip_matrix);
	M2d_mat_mult(flip_matrix, fshift_matrix, flip_matrix);
	M2d_mat_mult(flip_matrix, frotate_matrix, flip_matrix);
	M2d_mat_mult(flip_matrix, fscale_matrix, flip_matrix);
	M2d_mat_mult(flip_matrix, fshift_matrix_back, flip_matrix);

  for(int i = 1; ; i++) {
    int j = 0;
    printf("Frame %d\n", frame);

    M2d_mat_mult_points (jx, jy, shift_matrix, jx, jy, 5);

    G_rgb(0,0,0) ;  G_clear() ;
    G_rgb(1,1,0) ; 
    G_rgb(1,0,1) ;  G_line(0,500,500,0) ;

    j = (i) % 50;

    if (j == 0) {
      M2d_mat_mult(shift_matrix, flip_matrix, shift_matrix);
      M2d_mat_mult_points(jx, jy, flip_matrix, jx, jy, 5);
			M2d_mat_mult(shift_matrix, flip_matrix, shift_matrix);
    }
		
		G_rgb(0,0,1) ;  G_fill_polygon(jx,jy,5) ;
		
		frame++;

    G_wait_key() ;
    
  }
}