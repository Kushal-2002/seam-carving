#include <opencv2/opencv.hpp>
#include <iostream>
using namespace cv;
using namespace std;
void calculate_energy(const Mat& img,int **&energy,int rows,int cols){
    //Calculating energy

    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            int jL=(j==0)?0:j-1;
            int jR=(j==cols-1)?(cols-1):j+1;
            int iU=(i==0)?(0):i-1;
            int iD=(i==rows-1)?(rows-1):i+1;

            Vec3b left=img.at<Vec3b>(i,jL);
            Vec3b right=img.at<Vec3b>(i,jR);
            Vec3b up=img.at<Vec3b>(iU,j);
            Vec3b down=img.at<Vec3b>(iD,j);

            int dxB=int(right[0])-int(left[0]);
            int dxG=int(right[1])-int(left[1]);
            int dxR=int(right[2])-int(left[2]);

            int dyB=int(up[0])-int(down[0]);
            int dyG=int(up[1])-int(down[1]);
            int dyR=int(up[2])-int(down[2]);

            int x2=dxB*dxB+dxG*dxG+dxR*dxR;
            int y2=dyB*dyB+dyG*dyG+dyR*dyR;
            energy[i][j]=sqrt(x2+y2);

        }
        
    }
}
void build_matrix(int **M,int **energy,int rows,int cols){
    for(int j=0;j<cols;j++){
        M[0][j]=energy[0][j];
    }
    for(int i=1;i<rows;i++){
        for(int j=0;j<cols;j++){
        
            int up=M[i-1][j];
            int left=(j-1>=0)?M[i-1][j-1]:INT_MAX;
            int right=(j+1<=cols-1)?M[i-1][j+1]:INT_MAX;
            M[i][j]=energy[i][j]+min(up,min(left,right));
        }
    }
}
void build_matrix_horizontal(int **M, int **energy, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        M[i][0] = energy[i][0];
    }
    for (int j = 1; j < cols; j++) {
        for (int i = 0; i < rows; i++) {
            int left = M[i][j-1];
            int up   = (i-1 >= 0) ? M[i-1][j-1] : INT_MAX;
            int down = (i+1 < rows) ? M[i+1][j-1] : INT_MAX;
            M[i][j] = energy[i][j] + min(left, min(up, down));
        }
    }
}

void mark_vertical_seam(int **M,int rows,int cols,int *vertical_seam_path){
    int min_index=0;
    int min_ele=INT_MAX;

    for(int j=0;j<cols;j++){
        if(M[rows-1][j]<min_ele){
            min_ele=M[rows-1][j];
            min_index=j;
        }
    }

    
    vertical_seam_path[rows-1]=min_index;
    for(int i=rows-2;i>=0;i--){
        int prev_col=vertical_seam_path[i+1];
        int left=(prev_col-1>=0)?M[i][prev_col-1]:INT_MAX;
        int up=M[i][prev_col];
        int right=(prev_col+1<cols)?M[i][prev_col+1]:INT_MAX;

        min_ele=left;
        min_index=prev_col-1;
        if(up<min_ele){
            min_ele=up;
            min_index=prev_col;
        }
        if(right<min_ele){
            min_ele=right;
            min_index=prev_col+1;
        }
        vertical_seam_path[i]=min_index;
    }
}
void mark_horizontal_seam(int **M,int rows,int cols,int *horizontal_seam_path){
    int min_index=0;
    int min_ele=INT_MAX;

    for(int i=0;i<rows;i++){
        if(M[i][cols-1]<min_ele){
            min_ele=M[i][cols-1];
            min_index=i;
        }
    }

    
    horizontal_seam_path[cols-1]=min_index;
    for(int j=cols-2;j>=0;j--){
        int prev_row=horizontal_seam_path[j+1];
        int up=(prev_row-1>=0)?M[prev_row-1][j]:INT_MAX;
        int left=M[prev_row][j];
        int down=(prev_row+1<rows)?M[prev_row+1][j]:INT_MAX;

        min_ele=up;
        min_index=prev_row-1;
        if(left<min_ele){
            min_ele=left;
            min_index=prev_row;
        }
        if(down<min_ele){
            min_ele=down;
            min_index=prev_row+1;
        }
        horizontal_seam_path[j]=min_index;
    }
}
void delete_vertical_seam(Mat &img,int rows,int cols,int *vertical_seam_path){
    Mat resized_image(rows,cols-1,img.type());


    for(int i=0;i<rows;i++){
        int required_col=vertical_seam_path[i];
        int new_col=0;
        for(int j=0;j<cols;j++){
            if(j!=required_col){
                resized_image.at<Vec3b>(i,new_col)=img.at<Vec3b>(i,j);
                new_col++;
            }
        }
    }
    img=resized_image;
}
void delete_horizontal_seam(Mat &img,int rows,int cols,int *horizontal_seam_path){
    Mat resized_image(rows-1,cols,img.type());
    for(int j=0;j<cols;j++){
        int new_row=0;
        for(int i=0;i<rows;i++){
            if(i!=horizontal_seam_path[j]){
                resized_image.at<Vec3b>(new_row,j)=img.at<Vec3b>(i,j);
                // new_energy[new_row][j]=energy[i][j];
                new_row++;
            }
        }
    }
    img=resized_image;
}
void draw_horizontal_seam(Mat &img, int *horizontal_seam_path, int cols) {
    for (int j = 0; j < cols; j++) {
        int row = horizontal_seam_path[j];
        img.at<Vec3b>(row, j) = Vec3b(0,0,255);
    }
}
void draw_vertical_seam(Mat &img, int *vertical_seam_path, int rows) {
    for (int i = 0; i < rows; i++) {
        int col = vertical_seam_path[i];
        img.at<Vec3b>(i, col) = Vec3b(0, 0, 255);   
    }
}


int main(int argc,char **argv){

    Mat img=imread(argv[1]);
    int final_width=atoi(argv[2]);
    int final_height=atoi(argv[3]);

    if(img.empty()){
        cerr<<"Could not open file "<<argv[1]<<endl;
        return 2;
    }

    int rows=img.rows,cols=img.cols;
    int **energy=new int*[rows];
    for(int i=0;i<rows;i++){
        energy[i]=new int[cols];
    }
    
    // Dimension validation
    if (final_width <= 0 || final_height <= 0) {
        cerr << "Error: Final dimensions must be positive." << endl;
        return 3;
    }
    if (final_width > cols || final_height > rows) {
        cerr << "Error: Final dimensions (" << final_width << "x" << final_height 
             << ") are larger than the original image (" << cols << "x" << rows 
             << "). Seam carving only supports shrinking." << endl;
        return 4;
    }

    
    calculate_energy(img,energy,rows,cols);
    
    int **M=new int*[rows];
    for(int i=0;i<rows;i++){
        M[i]=new int[cols];
    }
    int *vertical_seam_path=new int[rows];
    
    //Vertical seam carving
    while(cols>final_width){

        calculate_energy(img,energy,rows,cols);
        
        build_matrix(M,energy,rows,cols);

        mark_vertical_seam(M,rows,cols,vertical_seam_path);

        draw_vertical_seam(img, vertical_seam_path, rows); 
        imshow("Vertical Seam", img);                      // show image
        waitKey(30);

        delete_vertical_seam(img,rows,cols,vertical_seam_path);

       

        cols--;
      
    }
    int *horizontal_seam_path=new int[cols];

    while(rows>final_height){
        calculate_energy(img,energy,rows,cols);

        build_matrix_horizontal(M,energy,rows,cols);

        mark_horizontal_seam(M,rows,cols,horizontal_seam_path);

        draw_horizontal_seam(img, horizontal_seam_path, cols);
        imshow("Horizontal Seam", img);
        waitKey(30);
        
        
        delete_horizontal_seam(img,rows,cols,horizontal_seam_path);

      
       
        rows--;

    }
    // freeing up space

    for(int i=0; i<rows; i++) delete[] energy[i];
    delete[] energy;

    for(int i=0;i<rows;i++){
        delete[] M[i];
    }
    delete[] M;
    delete[] vertical_seam_path;
    
        // prepare buffer for filename
    char outname[200];  

    // get base name from argv[1] (input file name)
    const char* infile = argv[1];
    // find last /
    const char* base = strrchr(infile, '/'); 
    if (base) base++;
    // no path, just filename 
    else base = infile;  

    snprintf(outname, sizeof(outname), "resized_%s", base);

    // save image
    imwrite(outname, img);
    return 0;
}