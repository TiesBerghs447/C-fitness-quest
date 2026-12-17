#ifndef MUSCLEGROUP_H
#define MUSCLEGROUP_H

#include "Muscle.h"

namespace fq
{
enum class MuscleGroup
{
    Chest,
    Shoulders,
    Back,
    Biceps,
    Triceps,
    Forearms,
    Abs,
    Glutes,
    Quadriceps,
    Hamstrings,
    Calves,
    Adductors,
    Abductors,
    Neck
};

// Vereiste 33: correct usage of inline function
// groupOf() zet een losse spier om naar de spiergroep waar hij bij hoort. Het is een kleine
// functie die in een header staat en door meerdere bestanden wordt gebruikt (statistieken,
// tests). inline voorkomt een dubbele definitie bij het linken.
inline MuscleGroup groupOf(Muscle muscle)
{
    switch (muscle)
    {
    case Muscle::UpperChest:
    case Muscle::MiddleChest:
    case Muscle::LowerChest:
    case Muscle::SerratusAnterior:
        return MuscleGroup::Chest;
    case Muscle::FrontDeltoid:
    case Muscle::SideDeltoid:
    case Muscle::RearDeltoid:
    case Muscle::TeresMinor:
        return MuscleGroup::Shoulders;
    case Muscle::UpperLats:
    case Muscle::LowerLats:
    case Muscle::UpperTraps:
    case Muscle::MiddleTraps:
    case Muscle::LowerTraps:
    case Muscle::Rhomboids:
    case Muscle::TeresMajor:
    case Muscle::SpinalErectors:
        return MuscleGroup::Back;
    case Muscle::BicepsLongHead:
    case Muscle::BicepsShortHead:
    case Muscle::Brachialis:
        return MuscleGroup::Biceps;
    case Muscle::TricepsLongHead:
    case Muscle::TricepsLateralHead:
    case Muscle::TricepsMedialHead:
        return MuscleGroup::Triceps;
    case Muscle::Brachioradialis:
    case Muscle::ForearmFlexors:
    case Muscle::ForearmExtensors:
        return MuscleGroup::Forearms;
    case Muscle::UpperAbs:
    case Muscle::LowerAbs:
    case Muscle::Obliques:
    case Muscle::TransverseAbdominis:
        return MuscleGroup::Abs;
    case Muscle::GluteusMaximus:
    case Muscle::GluteusMedius:
    case Muscle::GluteusMinimus:
        return MuscleGroup::Glutes;
    case Muscle::RectusFemoris:
    case Muscle::VastusLateralis:
    case Muscle::VastusMedialis:
    case Muscle::VastusIntermedius:
        return MuscleGroup::Quadriceps;
    case Muscle::BicepsFemoris:
    case Muscle::Semitendinosus:
    case Muscle::Semimembranosus:
        return MuscleGroup::Hamstrings;
    case Muscle::Gastrocnemius:
    case Muscle::Soleus:
        return MuscleGroup::Calves;
    case Muscle::AdductorMagnus:
    case Muscle::AdductorLongus:
    case Muscle::AdductorBrevis:
        return MuscleGroup::Adductors;
    case Muscle::TensorFasciaeLatae:
        return MuscleGroup::Abductors;
    case Muscle::NeckFlexors:
    case Muscle::NeckExtensors:
        return MuscleGroup::Neck;
    }
    return MuscleGroup::Chest;   // komt niet voor: elke spier staat hierboven
}

// Nederlandse naam van een spiergroep, voor in de UI
inline const char* groupName(MuscleGroup group)
{
    switch (group)
    {
    case MuscleGroup::Chest:      return "Borst";
    case MuscleGroup::Shoulders:  return "Schouders";
    case MuscleGroup::Back:       return "Rug";
    case MuscleGroup::Biceps:     return "Biceps";
    case MuscleGroup::Triceps:    return "Triceps";
    case MuscleGroup::Forearms:   return "Onderarmen";
    case MuscleGroup::Abs:        return "Buik";
    case MuscleGroup::Glutes:     return "Billen";
    case MuscleGroup::Quadriceps: return "Quadriceps";
    case MuscleGroup::Hamstrings: return "Hamstrings";
    case MuscleGroup::Calves:     return "Kuiten";
    case MuscleGroup::Adductors:  return "Binnenkant been";
    case MuscleGroup::Abductors:  return "Buitenkant heup";
    case MuscleGroup::Neck:       return "Nek";
    }
    return "";
}

// De zes assen van de radar op het TFT-scherm: kleine spiergroepen tellen mee bij een grote,
// zodat zes hoeken genoeg zijn voor een overzicht van je hele lichaam.
enum class RadarAxis
{
    Back,
    Chest,
    Core,
    Shoulders,
    Arms,
    Legs
};

constexpr int RadarAxisCount = 6;

// Vereiste 33: correct usage of inline function
// radarAxisOf() is net als groupOf() klein, staat in de header en wordt in de statistieken en
// in de test gebruikt.
inline RadarAxis radarAxisOf(MuscleGroup group)
{
    switch (group)
    {
    case MuscleGroup::Back:       return RadarAxis::Back;
    case MuscleGroup::Chest:      return RadarAxis::Chest;
    case MuscleGroup::Abs:        return RadarAxis::Core;
    case MuscleGroup::Shoulders:
    case MuscleGroup::Neck:       return RadarAxis::Shoulders;
    case MuscleGroup::Biceps:
    case MuscleGroup::Triceps:
    case MuscleGroup::Forearms:   return RadarAxis::Arms;
    case MuscleGroup::Glutes:
    case MuscleGroup::Quadriceps:
    case MuscleGroup::Hamstrings:
    case MuscleGroup::Calves:
    case MuscleGroup::Adductors:
    case MuscleGroup::Abductors:  return RadarAxis::Legs;
    }
    return RadarAxis::Legs;   // komt niet voor: elke groep staat hierboven
}
}

#endif // MUSCLEGROUP_H
