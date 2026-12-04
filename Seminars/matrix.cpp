#include <iostream>
#include <fstream>

#include <cmath>

using namespace std;

struct Vector{
    int n;
    double *data;
};

struct Matrix{
    int nrows;
    Vector * rows;
};

Vector create(double * data, int n){
    Vector res;
    res.n = n;
    res.data = new double[n];
    for(int i=0; i<n; i++){
        res.data[i] = data[i];
    }
    // альтернатива
    for(double *from = data, *to = res.data; from < data + n; from++, to++){
        *to = *from;
    }
    return res;
}

Matrix create(double data[][3], int nrows, int ncols){
    Matrix res;
    res.nrows = nrows;
    res.rows = new Vector[nrows];
    for(int i=0; i<nrows; i++){
        res.rows[i] = create(data[i], ncols);
    }
    return res;
}

ostream & operator << (ostream & out, const Vector &v){
    for(int i=0;i<v.n; i++){
        out << v.data[i] << "\t";
    }
    out << endl;
    return out;
}

ostream & operator << (ostream & out, const Matrix &m){
    for(int i=0;i<m.nrows; i++){
        out << m.rows[i];
    }
    out << endl;
    return out;
}

double dot(const Vector &v1, const Vector &v2){
    double res = 0.0;
    for(int i=0; i<v1.n; i++){
        res += v1.data[i] * v2.data[i];
    }
    return res;
}

Vector mult(const Matrix &m, const Vector &v){
    Vector res;
    res.data = new double[m.nrows];
    res.n = m.nrows;
    for(int i=0; i<m.nrows;i++){
        res.data[i] = dot(m.rows[i], v);
    }
    return res;
}


int main(){
    double V[3]{1,2,3};
    double phi = M_PI_4;
    double M[3][3]{{cos(phi), -sin(phi), 0},{sin(phi), cos(phi), 0},{0,0,1}};
    Vector v = create(V, 3);
    Matrix m = create(M, 3, 3);
    cout << m << v;
    Vector vr = mult(m, v);
    cout << vr;
}