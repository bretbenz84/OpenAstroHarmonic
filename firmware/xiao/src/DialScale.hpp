#pragma once
// Total tilt in hundredths of a degree. Radii match the printed rings.
constexpr float dialRadius(float m) {
    return m<=50 ? 0.72f*m :
           m<=100 ? 36.f+0.48f*(m-50) :
           m<=200 ? 60.f+0.24f*(m-100) :
           m<=400 ? 84.f+0.12f*(m-200) : 108.f;
}
