#ifndef UTILS_H
#define UTILS_H

namespace fq
{
// Vereiste 34: useful template function or class
// clampValue() houdt een waarde binnen een minimum en maximum, voor elk type dat je met < kunt
// vergelijken (int, double, uint8_t, ...). Zonder template zou ik dit per type opnieuw moeten
// schrijven. We gebruiken het voor de RPE van een set, en later bv. voor percentages.
template <typename T>
T clampValue(const T& value, const T& minValue, const T& maxValue)
{
    if (value < minValue) return minValue;
    if (value > maxValue) return maxValue;
    return value;
}
}

#endif // UTILS_H