// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE /fp:fast
class Matrix3 {
public:
    float elt[3][3];
    Matrix3() {}
    
    Matrix3& operator*=(const Matrix3& rkMatrix);
};
Matrix3& Matrix3::operator*=(const Matrix3& rkMatrix)
{
    Matrix3 mulMat;
    for (int iRow = 0; iRow < 3; ++iRow) {
        for (int iCol = 0; iCol < 3; ++iCol) {
            mulMat.elt[iRow][iCol] =
                elt[iRow][0] * rkMatrix.elt[0][iCol] +
                elt[iRow][1] * rkMatrix.elt[1][iCol] +
                elt[iRow][2] * rkMatrix.elt[2][iCol];
        }
    }
    *this = mulMat;
    return *this;
}
