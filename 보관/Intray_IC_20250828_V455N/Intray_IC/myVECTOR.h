//
// 20030923. dhh
// 점의 이동, 회전용 함수 라이브러리.
// 기본 좌표계는 일반 2D좌표계로 x축방향은 오른쪽, y축 방향은 위쪽임.
// 각도는 반시계방향이 +방향임 - 주의! 윈도우즈 기본 좌표계상의 점들을 이 함수들의 인자로 사용할 때는 시계방향이 + 방향일 것임.
//
//---------------------------------------------------------------------------

#ifndef myVECTORH
#define myVECTORH
//---------------------------------------------------------------------------

#include <math.h>

#ifndef M_PI
#define M_PI (3.1415926535897932385)
#endif

template<class num_type>
struct _VECTOR2 {
    num_type x, y;
    _VECTOR2(num_type _x=0, num_type _y=0) : x(_x), y(_y) {}
    _VECTOR2(const _VECTOR2& rhs) : x(rhs.x), y(rhs.y) {}
    template<class POINT>
    POINT asPT() { POINT p; p.x=x; p.y=y; return p; }
    _VECTOR2 operator / (const _VECTOR2& rhs) { return _VECTOR2(x/rhs.x, y/rhs.y); }
    double lenth() { return sqrt(x*x + y*y); }
};

typedef _VECTOR2<double> VECTOR2;

inline VECTOR2 operator /(VECTOR2 a, double d) { return VECTOR2(a.x/d, a.y/d); }
inline VECTOR2 operator *(VECTOR2 a, double d) { return VECTOR2(a.x*d, a.y*d); }
inline VECTOR2 operator +(VECTOR2 a, double d) { return VECTOR2(a.x+d, a.y+d); }
inline VECTOR2 operator -(VECTOR2 a, double d) { return VECTOR2(a.x-d, a.y-d); }

inline double PolygonArea(const VECTOR2 * Pts, int nPts) {
    double sum=0;
    for(int i=0; i<nPts; ++i)
        sum += Pts[i].x * Pts[i+1].y - Pts[i+1].x * Pts[i].y;
    sum /= 2.;
    return sum;
}

#define DOT(A,B) ((A).x*(B).x + (A).y*(B).y)
#define PRODUCT(T1,T2,A) VECTOR2(DOT((T1),(A)),DOT((T2),(A)))

inline void ROUNDUP(VECTOR2& v)
{
	v.x = int(v.x + .5);
	v.y = int(v.y + .5);
}

inline VECTOR2 operator +(VECTOR2 a, VECTOR2 b)
{
    return VECTOR2(a.x+b.x, a.y+b.y);
}

inline VECTOR2 operator -(VECTOR2 a, VECTOR2 b)
{
    return VECTOR2(a.x-b.x, a.y-b.y);
}

// 벡터의 dot product를 구한다.

inline double Dot(VECTOR2& a, VECTOR2& b) {
    return a.x*b.x + a.y*b.y;
}

// 벡터의 길이를 구한다.

inline double Len(VECTOR2 p) {
    return sqrt(Dot(p,p));
}

// 두 벡터의 각도를 th라면 cos(th)값을 구한다.
inline double CosTh(VECTOR2 a, VECTOR2 b) {
    return Dot(a, b) / double(Len(a) * Len(b));
}

// 벡터의 X축에 대한 각도를 구한다.
// todo : 각도가 부정확?
inline double Angle(VECTOR2 a) {
    if (a.x == 0)
        return a.y > 0 ? M_PI/2. : -M_PI/2.;
    return atan2(a.y, double(a.x));
}

// 두 벡터의 양의 각도를 구한다.(??)
inline double AbsAngle(VECTOR2 a, VECTOR2 b) {
//    return acos(CosTh(a, b));
    double tmp = Len(a)*Len(b);
    if (tmp==0) return 0;
    return acos(Dot(a,b)/tmp);
}

// a에서 b로의 반시계방향 각도를 구한다.

//inline double Angle(VECTOR2 a, VECTOR2 b) {
//    return Angle(b) - Angle(a);
//}

inline double Angle(VECTOR2 a, VECTOR2 b) {
    double angle = AbsAngle(a, b);
    VECTOR2 poly[] = { a, VECTOR2(0, 0), b };
    double area = PolygonArea(poly, 3);
    return area > 0 ? -angle : angle;
}


// 점 p를 (0,0)을 중심으로 th각도(radian)만큼 회전한다.

inline VECTOR2 Rotate(VECTOR2 p, double th) {
    return VECTOR2(cos(th)*p.x - sin(th)*p.y, sin(th)*p.x + cos(th)*p.y);
}

// 회전의 중심점 org를 중심으로 회전한다.

inline VECTOR2 Rotate(VECTOR2 p, double th, VECTOR2 org) {
    return Rotate(p - org, th) + org;
}

// A, B가 A1, B1으로 선형 변환될 때 X의 변환점을 구한다.
inline VECTOR2 RotateTrans(const VECTOR2& A, const VECTOR2& B, const VECTOR2& A1, const VECTOR2& B1, const VECTOR2& X) {
	double th = Angle(B-A, B1-A1);
    return Rotate(X, th, A) + (A1-A);
}

#define DOT(A,B) ((A).x*(B).x + (A).y*(B).y)
#define PRODUCT(T1,T2,A) VECTOR2(DOT((T1),(A)),DOT((T2),(A)))

// A, B가 A1, B1으로 선형 변환될 때 X의 변환점을 구한다.
inline VECTOR2 RotateTransFast(const VECTOR2& A, const VECTOR2& A1, double costh, double sinth, const VECTOR2& X) {
//	return A1 + PRODUCT(VECTOR2(cos_th, -sin_th), VECTOR2(sin_th, cos_th), (X-A));
		return VECTOR2(A1.x + costh * (-A.x + X.x) - sinth * (-A.y + X.y), A1.y + sinth * (-A.x + X.x) + costh * (-A.y + X.y));
}

// 점 B1을 A1을 중심으로 회전해서 두 직선 AB, A1B1의 각이 0도가 되는 B1의 회전점을 구한다.

inline VECTOR2 ParallelPoint(VECTOR2 A, VECTOR2 B, VECTOR2 A1, VECTOR2 B1) {
    return Rotate(B1, -Angle(B-A, B1-A1), A1);
}

//  P1, Q1의 중앙점이 P, Q의 중앙점에 오면서 동시에 P1, Q1이 직선 PQ상에 오도록 하는 평행이동 벡터(move)와 회전 각도(angle:degree)를 구한다.
// 주의! 회전의 중심은 P, Q의 중앙점.
inline void CalcRotTrans(VECTOR2 P, VECTOR2 Q, VECTOR2 P1, VECTOR2 Q1, double& angle, VECTOR2& move)
{
    VECTOR2
        A = Q-P,
        B = Q1-P1;

    VECTOR2
        M = (P+Q)/2.,
        M1 = (P1+Q1)/2.;
    move = M - M1;
//        M2 = Rotate(M1, angle, M),

    angle = Angle(A, B) * 180 / M_PI;
}

#endif
