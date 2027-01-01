#ifndef MUSCLE_H
#define MUSCLE_H

namespace fq
{
enum class Muscle
{
    // Chest
    UpperChest,
    MiddleChest,
    LowerChest,
    SerratusAnterior,

    // Shoulders
    FrontDeltoid,
    SideDeltoid,
    RearDeltoid,

    // Lats
    UpperLats,
    LowerLats,

    // Traps
    UpperTraps,
    MiddleTraps,
    LowerTraps,

    // Other Back
    Rhomboids,
    TeresMajor,
    TeresMinor,
    SpinalErectors,

    // Biceps
    BicepsLongHead,
    BicepsShortHead,
    Brachialis,
    Brachioradialis,

    // Triceps
    TricepsLongHead,
    TricepsLateralHead,
    TricepsMedialHead,

    // Forearms
    ForearmFlexors,
    ForearmExtensors,

    // Abs
    UpperAbs,
    LowerAbs,
    Obliques,
    TransverseAbdominis,

    // Glutes
    GluteusMaximus,
    GluteusMedius,
    GluteusMinimus,

    // Quadriceps
    RectusFemoris,
    VastusLateralis,
    VastusMedialis,
    VastusIntermedius,

    // Hamstrings
    BicepsFemoris,
    Semitendinosus,
    Semimembranosus,

    // Calves
    Gastrocnemius,
    Soleus,

    // Adductors
    AdductorMagnus,
    AdductorLongus,
    AdductorBrevis,

    // Abductors
    TensorFasciaeLatae,

    // Neck
    NeckFlexors,
    NeckExtensors
};

// Nederlandse naam van een spier, voor in de UI (bv. de tooltip van de body map)
inline const char* muscleName(Muscle muscle)
{
    switch (muscle)
    {
    case Muscle::UpperChest: return "Bovenste borst";
    case Muscle::MiddleChest: return "Middelste borst";
    case Muscle::LowerChest: return "Onderste borst";
    case Muscle::SerratusAnterior: return "Serratus anterior";
    case Muscle::FrontDeltoid: return "Voorste deltaspier";
    case Muscle::SideDeltoid: return "Zijdelingse deltaspier";
    case Muscle::RearDeltoid: return "Achterste deltaspier";
    case Muscle::UpperLats: return "Bovenste lats";
    case Muscle::LowerLats: return "Onderste lats";
    case Muscle::UpperTraps: return "Bovenste trapezius";
    case Muscle::MiddleTraps: return "Middelste trapezius";
    case Muscle::LowerTraps: return "Onderste trapezius";
    case Muscle::Rhomboids: return "Rhomboids";
    case Muscle::TeresMajor: return "Teres major";
    case Muscle::TeresMinor: return "Teres minor";
    case Muscle::SpinalErectors: return "Rugstrekkers";
    case Muscle::BicepsLongHead: return "Biceps, lange kop";
    case Muscle::BicepsShortHead: return "Biceps, korte kop";
    case Muscle::Brachialis: return "Brachialis";
    case Muscle::Brachioradialis: return "Brachioradialis";
    case Muscle::TricepsLongHead: return "Triceps, lange kop";
    case Muscle::TricepsLateralHead: return "Triceps, zijkop";
    case Muscle::TricepsMedialHead: return "Triceps, binnenkop";
    case Muscle::ForearmFlexors: return "Onderarmbuigers";
    case Muscle::ForearmExtensors: return "Onderarmstrekkers";
    case Muscle::UpperAbs: return "Bovenste buikspieren";
    case Muscle::LowerAbs: return "Onderste buikspieren";
    case Muscle::Obliques: return "Schuine buikspieren";
    case Muscle::TransverseAbdominis: return "Dwarse buikspier";
    case Muscle::GluteusMaximus: return "Gluteus maximus";
    case Muscle::GluteusMedius: return "Gluteus medius";
    case Muscle::GluteusMinimus: return "Gluteus minimus";
    case Muscle::RectusFemoris: return "Rectus femoris";
    case Muscle::VastusLateralis: return "Vastus lateralis";
    case Muscle::VastusMedialis: return "Vastus medialis";
    case Muscle::VastusIntermedius: return "Vastus intermedius";
    case Muscle::BicepsFemoris: return "Biceps femoris";
    case Muscle::Semitendinosus: return "Semitendinosus";
    case Muscle::Semimembranosus: return "Semimembranosus";
    case Muscle::Gastrocnemius: return "Gastrocnemius";
    case Muscle::Soleus: return "Soleus";
    case Muscle::AdductorMagnus: return "Adductor magnus";
    case Muscle::AdductorLongus: return "Adductor longus";
    case Muscle::AdductorBrevis: return "Adductor brevis";
    case Muscle::TensorFasciaeLatae: return "Tensor fasciae latae";
    case Muscle::NeckFlexors: return "Nekbuigers";
    case Muscle::NeckExtensors: return "Nekstrekkers";
    }
    return "";
}

// Naam van de waarde zelf (bv. "UpperChest"). Zo heten ook de objecten in het 3D-model body.obj.
inline const char* muscleKey(Muscle muscle)
{
    switch (muscle)
    {
    case Muscle::UpperChest: return "UpperChest";
    case Muscle::MiddleChest: return "MiddleChest";
    case Muscle::LowerChest: return "LowerChest";
    case Muscle::SerratusAnterior: return "SerratusAnterior";
    case Muscle::FrontDeltoid: return "FrontDeltoid";
    case Muscle::SideDeltoid: return "SideDeltoid";
    case Muscle::RearDeltoid: return "RearDeltoid";
    case Muscle::UpperLats: return "UpperLats";
    case Muscle::LowerLats: return "LowerLats";
    case Muscle::UpperTraps: return "UpperTraps";
    case Muscle::MiddleTraps: return "MiddleTraps";
    case Muscle::LowerTraps: return "LowerTraps";
    case Muscle::Rhomboids: return "Rhomboids";
    case Muscle::TeresMajor: return "TeresMajor";
    case Muscle::TeresMinor: return "TeresMinor";
    case Muscle::SpinalErectors: return "SpinalErectors";
    case Muscle::BicepsLongHead: return "BicepsLongHead";
    case Muscle::BicepsShortHead: return "BicepsShortHead";
    case Muscle::Brachialis: return "Brachialis";
    case Muscle::Brachioradialis: return "Brachioradialis";
    case Muscle::TricepsLongHead: return "TricepsLongHead";
    case Muscle::TricepsLateralHead: return "TricepsLateralHead";
    case Muscle::TricepsMedialHead: return "TricepsMedialHead";
    case Muscle::ForearmFlexors: return "ForearmFlexors";
    case Muscle::ForearmExtensors: return "ForearmExtensors";
    case Muscle::UpperAbs: return "UpperAbs";
    case Muscle::LowerAbs: return "LowerAbs";
    case Muscle::Obliques: return "Obliques";
    case Muscle::TransverseAbdominis: return "TransverseAbdominis";
    case Muscle::GluteusMaximus: return "GluteusMaximus";
    case Muscle::GluteusMedius: return "GluteusMedius";
    case Muscle::GluteusMinimus: return "GluteusMinimus";
    case Muscle::RectusFemoris: return "RectusFemoris";
    case Muscle::VastusLateralis: return "VastusLateralis";
    case Muscle::VastusMedialis: return "VastusMedialis";
    case Muscle::VastusIntermedius: return "VastusIntermedius";
    case Muscle::BicepsFemoris: return "BicepsFemoris";
    case Muscle::Semitendinosus: return "Semitendinosus";
    case Muscle::Semimembranosus: return "Semimembranosus";
    case Muscle::Gastrocnemius: return "Gastrocnemius";
    case Muscle::Soleus: return "Soleus";
    case Muscle::AdductorMagnus: return "AdductorMagnus";
    case Muscle::AdductorLongus: return "AdductorLongus";
    case Muscle::AdductorBrevis: return "AdductorBrevis";
    case Muscle::TensorFasciaeLatae: return "TensorFasciaeLatae";
    case Muscle::NeckFlexors: return "NeckFlexors";
    case Muscle::NeckExtensors: return "NeckExtensors";
    }
    return "";
}

// Alle spieren in volgorde, om over het enum te lopen of een naam uit het 3D-model terug te vinden
inline constexpr Muscle AllMuscles[] = {
    Muscle::UpperChest,
    Muscle::MiddleChest,
    Muscle::LowerChest,
    Muscle::SerratusAnterior,
    Muscle::FrontDeltoid,
    Muscle::SideDeltoid,
    Muscle::RearDeltoid,
    Muscle::UpperLats,
    Muscle::LowerLats,
    Muscle::UpperTraps,
    Muscle::MiddleTraps,
    Muscle::LowerTraps,
    Muscle::Rhomboids,
    Muscle::TeresMajor,
    Muscle::TeresMinor,
    Muscle::SpinalErectors,
    Muscle::BicepsLongHead,
    Muscle::BicepsShortHead,
    Muscle::Brachialis,
    Muscle::Brachioradialis,
    Muscle::TricepsLongHead,
    Muscle::TricepsLateralHead,
    Muscle::TricepsMedialHead,
    Muscle::ForearmFlexors,
    Muscle::ForearmExtensors,
    Muscle::UpperAbs,
    Muscle::LowerAbs,
    Muscle::Obliques,
    Muscle::TransverseAbdominis,
    Muscle::GluteusMaximus,
    Muscle::GluteusMedius,
    Muscle::GluteusMinimus,
    Muscle::RectusFemoris,
    Muscle::VastusLateralis,
    Muscle::VastusMedialis,
    Muscle::VastusIntermedius,
    Muscle::BicepsFemoris,
    Muscle::Semitendinosus,
    Muscle::Semimembranosus,
    Muscle::Gastrocnemius,
    Muscle::Soleus,
    Muscle::AdductorMagnus,
    Muscle::AdductorLongus,
    Muscle::AdductorBrevis,
    Muscle::TensorFasciaeLatae,
    Muscle::NeckFlexors,
    Muscle::NeckExtensors,
};
}
#endif // MUSCLE_H