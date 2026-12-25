#ifndef MATRIX_H
#define MATRIX_H

#include <type_traits>
#include <cassert>
#include <cmath>
#include <vector>
#include <iostream>
#include <stdexcept>
#include <concepts>
#include "precision.h"
template <typename T>

requires std::is_arithmetic_v<T>

class Matrix
{
    private:
    size_t rows;
    size_t cols;
    std::vector<std::vector<T>> matrix;
    
    public:
    // Initializing the Matrix object

    Matrix(int x, int y){
        //assert(rows > 0 && cols > 0 && "The matrix dimenstions must not to be negative or null");
        if (x <= 0 || y <= 0){
            throw std::out_of_range("Invalid Dimentions for creating a Matrix!");
        }
        rows = static_cast<size_t>(x);
        cols = static_cast<size_t>(y);

        matrix.resize(rows, std::vector<T>(cols, T{}));
    }
    void resize(size_t r, size_t c){
        rows = r;
        cols = c;
        matrix.resize(rows);
        for (int i = 0; i < rows ;i++){
            matrix[i].resize(cols,T{0});
        }
    }
    
    // Getting rows
    int getRow() const { return this->rows; }

    // Getting columns
    int getCols() const { return this->cols; }
    
    // Matrix getter functions
    std::vector<std::vector<T>> &at() { return this->matrix; }
    const std::vector<std::vector<T>> &at() const { return this->matrix; }
    
    // Subscript operator overloads
    const std::vector<T> &operator[](size_t index) const { return matrix[index]; }
    std::vector<T> &operator[](size_t index) { return matrix[index]; }
    // old method printing a matrix
    /*void showMat() const
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                std::cout << this->matrix[i][j] << ' ';
                }
                std::cout << '\n';
                }
    }*/
   //overloaded operator<< for printing a matrix
   friend std::ostream& operator<< (std::ostream& out,const Matrix<T>& mat){
       for(size_t i = 0; i < mat.getRow(); i++){
           for(size_t j = 0; j < mat.getCols(); j++){
               out << mat.at()[i][j] << ' ';
            }
            out << '\n';
        }
        return out;
   };
   friend std::istream& operator>> (std::istream& in, Matrix<T>& mat){
       for (size_t i = 0;i < mat.getRow() ;i++){
           for (size_t j = 0; j < mat.getCols(); j++){
               std::cout << "M[" << i+1 << "][" << j+1 << "] = ";
               in >> mat.at()[i][j];
            }
        }
        return in;
    }
    
    /*void FillMat()
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                std::cout << "M[" << i+1 << "][" << j+1 << "] = ";
                std::cin >> matrix[i][j];
            }
        }
    }
    */
    // Matrix Addition
    Matrix<T> operator+(const Matrix &rightOp) const
    {
        //assert(rightOp.getCols() == this->getCols() && rightOp.getRow() == this->getRow());
        if (rightOp.getCols() !=  this->getCols() || rightOp.getRow() != this->getRow()){
            throw std::out_of_range("The Dimenstions of both matrices operands must be equal!");
        }
        Matrix<T> temp(rows, cols);
        for (size_t i = 0; i < rows; i++)
        {
            for (size_t j = 0; j < cols; j++)
            {
                temp.matrix[i][j] = this->matrix[i][j] + rightOp.matrix[i][j];
            }
        }
        return temp;
    }

    // Subtraction
    Matrix<T> operator-(const Matrix &rightOp) const
    {
        //assert(rightOp.getCols() == this->getCols() && rightOp.getRow() == this->getRow() && "the row and cols must be equal to both matrices!");

        if (rightOp.getCols() != this->getCols() || rightOp.getRow() != this->getRow()){


            throw std::out_of_range("the rows and columns dimenstions must be equal to both matrices!");
        }
        Matrix<T> temp(this->rows, rightOp.getCols());
        for (size_t i = 0; i < rows; i++)
        {
            for (size_t j = 0; j < cols; j++)
            {
                temp.at()[i][j] = this->matrix[i][j] - rightOp.matrix[i][j];
            }
        }
        return temp;
    }
    
    // Matrix Multiplication
    Matrix<T> operator*(const Matrix &rightOp) const
    {
        //int l = 0,r = 0;
        T sum{};
        //assert(this->cols == rightOp.getRow() && "the cols of left hand must be equal to the right hand rows!");
        if (this->cols != rightOp.getRow()){
            throw std::out_of_range("the columns of left operand must be equal to the right rows!");
        };
        Matrix<T> temp(this->getRow(), rightOp.getCols());
        for (size_t i = 0; i < this->rows; i++)
        {
            for (size_t j = 0; j < rightOp.getCols(); j++)
            { sum = 0;
                for (size_t k = 0; k < this->cols; k++)
                {
                    sum += this->matrix[i][k] * rightOp.at()[k][j];
                }
                temp.at()[i][j] = sum;
            }
        }
        return temp;
    }

    // Scalar Multiplication
    Matrix<T> operator*(T scalar) const
    {
        Matrix<T> temp(this->rows, this->cols);
        for (size_t i = 0; i < rows; i++)
        {
            for (size_t j = 0; j < cols; j++)
            {
                temp.at()[i][j] = this->at()[i][j] * scalar;
            }
        }
        return temp;
    }
    
    // Transpose
    Matrix<T> Transpose() const
    {
        Matrix<T> res(this->getCols(), this->getRow());
        for (size_t i = 0; i < rows; i++)
        {
            for (size_t j = 0; j < cols; j++)
            {
                res.matrix[j][i] = this->matrix[i][j];
            }
        }
        return res;
    }
    
    T Determinant() const
    {
        //assert(this->rows == this->cols && "the matrix sizes must be n x n");
        if (this->rows != this->cols){
            throw std::invalid_argument("The Matrix Must Be Square!");
        }
        if (rows == 1 && cols == 1)
        {
            return matrix[0][0];
        }
        else
        {
            T d = 0;
            int sign = 1;
            for (size_t i = 0; i < cols; i++)
            {
                d += sign * this->matrix[0][i] * this->Minor(0, i, *this);
                sign *= -1;
            }
            return d;
        }
    }

    T Minor(size_t i, size_t j, const Matrix<T> &mat) const
    {
        //assert(mat.getRow() == mat.getCols() && i < mat.getRow() && j < mat.getCols() && i >= 0 && j >= 0 && "the matrix must be square and its indexs not to be outside boundiaries and must be in rows and cols range");
        if (mat.getCols() <= 1 || mat.getRow() <= 1){
            throw std::out_of_range("Invalid Submatrix for Minor (0x0)!");
        }
        Matrix<T> minormat(mat.getRow() - 1, mat.getCols() - 1);

        size_t k = 0;
        size_t g = 0;
        for (size_t x = 0; x < mat.getRow(); x++)
        {
            for (size_t y = 0; y < mat.getCols(); y++)
            {
                if (!(x == i || y == j))
                {
                    minormat.at()[k][g] = mat.at()[x][y];
                    g++;
                    if (g == minormat.getCols())
                    {
                        g = 0;
                        k++;
                    }
                }
            }
        }
        return minormat.Determinant();
    }

    // The cofactor of the matrix
    Matrix<T> CofactorMat() const
    {
        //assert(this->getRow() == this->getCols() && "the matrix dimensions must be square!");
        if (this->getRow() != this->getCols()){
            throw std::invalid_argument("the Matrix is not square to be Cofactored!");
        }
        if (this->rows == 1 && this->cols == 1){
            Matrix<T> cofactor(1,1);
            cofactor.at()[0][0] = T{1};
            return cofactor;
        }
        else{
        Matrix<T> cofactor(this->rows, this->cols);
        for (int i = 0; i < this->rows; i++)
        {
            for (int j = 0; j < this->cols; j++)
            {
                cofactor.at()[i][j] = (((i+j) % 2==0) ? T{1} : T{-1}) * Minor(i, j, *this);
            }
        }
        return cofactor;
        }
    }
    
    Matrix<T> Adjoint() const
    {
        assert(this->rows == this->cols && "the matrix must be square!");
        Matrix<T> temp(this->rows, this->cols);
        temp = *this;
        temp = temp.CofactorMat();
        temp = temp.Transpose();
        return temp;
    }
    
    Matrix<double> Inverse() const
    {
    double det = static_cast<double>(this->Determinant());
    if (isZero(det)) {
        throw std::invalid_argument("the det must be != 0 to be invertible!");
    }

    double invdet = 1.0 / det;
    Matrix<T> cof = this->CofactorMat();
    Matrix<double> temp(this->rows, this->cols);
    for (size_t i = 0; i < this->rows; ++i) {
        for (size_t j = 0; j < this->cols; ++j) {
            temp.at()[i][j] = static_cast<double>(cof.at()[i][j]);
        }
    }
        temp = temp.Transpose();
        temp = temp * invdet;
        return temp;
    }
    Matrix<T> Identity(int order) const{
        Matrix<T> temp (order,order);
        for (int i = 0; i < order; i++){
            temp.at()[i][i]=T{1};
        }
        return temp;
    }
    
    bool isEigenValue(T eigenval) const {
        //assert(this->rows == this->cols && "the matrix must be square to be eigenvalue!");
        if (this->rows != this->cols){
            throw std::invalid_argument("The Matrix Must be Square!");
        }
        Matrix<T> temp(this->rows,this->rows);
        temp = temp + (*this - (Identity(rows) * eigenval));
        if constexpr (std::floating_point<T>){

            if (isZero(temp.Determinant())){

            return true;
            }
            else{
                return false;
            }
        }
        
        else{

            if (temp.Determinant() == T{0}){

                return true;
            }
            else{
                return false;
            }
        }
        
    }
    bool isNullMat() const{
        for(int i = 0; i < this->rows; i++){
            for(int j = 0; j < this->cols; j++){
                if constexpr(std::floating_point<T>){
                    if (!isZero(this->at()[i][j])){
                        return false;
                    }
                }
                else
                {
                    if (this->at()[i][j] != T{0}){
                        return false;
                    }

                }
                }
            }
        return true;
    }

    bool isEigenVec(const Matrix<T>& vectoreigen ,T eigenval) const{
        assert(vectoreigen.getCols() == 1 && isEigenValue(eigenval) && this->getRow() == vectoreigen.getRow() && "it must be vector and true eigenvalue to be eigenvector!");
        Matrix<T> temp (this->getRow(),this->cols);
        temp = ((*this - (Identity(rows) * eigenval)) * vectoreigen);
        if (temp.isNullMat() == true){
            return true;
        }
        else{
            return false;
        }
    }
    
    bool isIdentity() const{
        assert(this->rows == this->cols && "the matrix must be square to be identity!");
        Matrix<T> temp(this->rows,this->cols);
        temp = temp + (*this - Identity(this->rows));
        if (temp.isNullMat() == true){
            return true;
        }
        else{
            return false;
        }

    }
    
    bool isInverse(const Matrix<T>& Inv) const{
        assert(this->rows == this->cols && Inv.getRow()==Inv.getCols() && "the matrix must be square and the inverse must be square too!");
        Matrix<T> temp(this->rows,this->cols);
        temp = (*this * Inv);
        Matrix<T> temp2 (this->rows,this->cols);
        temp2 = (Inv * (*this));
        if (temp.isIdentity() == true && temp2.isIdentity() == true){
            return true;
        }
        else{
            return false;
        }
    }
    inline T Trace() const{
        assert(this->rows == this->cols && "the matrix must be square to find the Trace");
        T Trace = T{0};
        for (int i = 0; i < this->rows;i++){
            Trace += this->matrix[i][i];
        }
        return Trace;
    }
    
}; // <--- Correctly closing the class here
#endif