#include "ExerciseDatabase.h"

#include <algorithm>
#include "ExerciseCategory.h"
#include "ExerciseDefinition.h"
#include "RecoveryDatabase.h"
#include "CardioDatabase.h"

namespace fq
{

// Vereiste 60: a nice extra that you think that should deserve grading (stuff you put time in and is not rewarded by an item above)
// Samen met RecoveryDatabase en CardioDatabase bevat de app 156 oefeningen (kracht, fysio, stretches en
// cardio), elk met spiergroepen en een stapsgewijze uitleg hoe je de oefening goed uitvoert.
ExerciseDefinition ExerciseDatabase::createBenchPress()
{
    ExerciseDefinition exercise(
        "Bench Press",
        ExerciseCategory::Chest,
        false,
        0.0,
        true,
        "barbell",
        "Barbell bench press voor de borst");

    exercise.addMuscleActivation(
        Muscle::MiddleChest,
        0.45);

    exercise.addMuscleActivation(
        Muscle::UpperChest,
        0.20);

    exercise.addMuscleActivation(
        Muscle::FrontDeltoid,
        0.15);

    exercise.addMuscleActivation(
        Muscle::TricepsLongHead,
        0.10);

    exercise.addMuscleActivation(
        Muscle::TricepsLateralHead,
        0.10);

    return exercise;
}

ExerciseDefinition ExerciseDatabase::createInclineBenchPress()
{
    ExerciseDefinition exercise(
        "Incline Bench Press",
        ExerciseCategory::Chest,
        false,
        0.0,
        true,
        "barbell",
        "Barbell bench press op een schuine bank");

    exercise.addMuscleActivation(
        Muscle::UpperChest,
        0.45);

    exercise.addMuscleActivation(
        Muscle::MiddleChest,
        0.25);

    exercise.addMuscleActivation(
        Muscle::FrontDeltoid,
        0.20);

    exercise.addMuscleActivation(
        Muscle::TricepsLongHead,
        0.10);

    return exercise;
}

// Hulpfunctie: maakt een oefening en zet meteen de spierverdeling erin. Zo hoeft niet elke
// oefening een eigen functie te hebben.
ExerciseDefinition ExerciseDatabase::make(const std::string& name,
                                          ExerciseCategory category,
                                          bool bodyweightExercise,
                                          double bodyweightPercentage,
                                          bool canAddExternalWeight,
                                          const std::string& equipment,
                                          const std::string& description,
                                          std::initializer_list<std::pair<Muscle, double>> muscles)
{
    ExerciseDefinition exercise(name, category, bodyweightExercise, bodyweightPercentage,
                                canAddExternalWeight, equipment, description);
    for (const auto& muscle : muscles)
    {
        exercise.addMuscleActivation(muscle.first, muscle.second);
    }
    return exercise;
}

// De spierverdeling per oefening is een schatting op basis van EMG-onderzoek (%MVC per spier),
// omgerekend naar een aandeel per spier. Per oefening tellen de aandelen op tot 1.0.
// Bij bodyweight-oefeningen is het percentage het deel van het lichaamsgewicht dat je tilt.
std::vector<ExerciseDefinition>
ExerciseDatabase::getAllExercises()
{
    std::vector<ExerciseDefinition> all =
        {
        createBenchPress(),
        createInclineBenchPress(),
        make("Dumbbell Bench Press", ExerciseCategory::Chest, false, 0.00, true,
             "dumbbell", "Bankdrukken met dumbbells voor de borst",
             {
                {Muscle::MiddleChest, 0.45},
                {Muscle::UpperChest, 0.15},
                {Muscle::LowerChest, 0.10},
                {Muscle::FrontDeltoid, 0.15},
                {Muscle::TricepsLateralHead, 0.08},
                {Muscle::TricepsLongHead, 0.07}
             }),
        make("Push Up", ExerciseCategory::Chest, true, 0.64, true,
             "bodyweight", "Opdrukken met het eigen lichaamsgewicht",
             {
                {Muscle::MiddleChest, 0.40},
                {Muscle::UpperChest, 0.10},
                {Muscle::LowerChest, 0.10},
                {Muscle::FrontDeltoid, 0.15},
                {Muscle::TricepsLateralHead, 0.10},
                {Muscle::SerratusAnterior, 0.05},
                {Muscle::TransverseAbdominis, 0.10}
             }),
        make("Dips", ExerciseCategory::Chest, true, 0.95, true,
             "dip bars", "Dippen aan de brug, voor onderste borst en triceps",
             {
                {Muscle::LowerChest, 0.35},
                {Muscle::MiddleChest, 0.10},
                {Muscle::TricepsLongHead, 0.15},
                {Muscle::TricepsLateralHead, 0.15},
                {Muscle::TricepsMedialHead, 0.10},
                {Muscle::FrontDeltoid, 0.15}
             }),
        make("Cable Fly", ExerciseCategory::Chest, false, 0.00, true,
             "cable", "Flyes aan de kabel, isolatie voor de borst",
             {
                {Muscle::MiddleChest, 0.50},
                {Muscle::UpperChest, 0.15},
                {Muscle::LowerChest, 0.20},
                {Muscle::FrontDeltoid, 0.15}
             }),
        make("Overhead Press", ExerciseCategory::Shoulders, false, 0.00, true,
             "barbell", "Staand drukken boven het hoofd",
             {
                {Muscle::FrontDeltoid, 0.40},
                {Muscle::SideDeltoid, 0.20},
                {Muscle::TricepsLongHead, 0.10},
                {Muscle::TricepsLateralHead, 0.10},
                {Muscle::UpperChest, 0.10},
                {Muscle::UpperTraps, 0.10}
             }),
        make("Lateral Raise", ExerciseCategory::Shoulders, false, 0.00, true,
             "dumbbell", "Zijwaarts heffen voor de zijkant van de schouder",
             {
                {Muscle::SideDeltoid, 0.70},
                {Muscle::FrontDeltoid, 0.10},
                {Muscle::UpperTraps, 0.15},
                {Muscle::RearDeltoid, 0.05}
             }),
        make("Face Pull", ExerciseCategory::Shoulders, false, 0.00, true,
             "cable", "Kabel naar het gezicht trekken, achterkant schouder",
             {
                {Muscle::RearDeltoid, 0.40},
                {Muscle::MiddleTraps, 0.20},
                {Muscle::Rhomboids, 0.15},
                {Muscle::TeresMinor, 0.15},
                {Muscle::SideDeltoid, 0.10}
             }),
        make("Deadlift", ExerciseCategory::Back, false, 0.00, true,
             "barbell", "Barbell van de grond tillen tot rechtop staan",
             {
                {Muscle::SpinalErectors, 0.25},
                {Muscle::GluteusMaximus, 0.25},
                {Muscle::BicepsFemoris, 0.10},
                {Muscle::Semitendinosus, 0.05},
                {Muscle::Semimembranosus, 0.05},
                {Muscle::VastusLateralis, 0.10},
                {Muscle::UpperTraps, 0.10},
                {Muscle::ForearmFlexors, 0.05},
                {Muscle::AdductorMagnus, 0.05}
             }),
        make("Pull Up", ExerciseCategory::Back, true, 1.00, true,
             "pull-up bar", "Optrekken aan een stang met bovenhandse greep",
             {
                {Muscle::UpperLats, 0.30},
                {Muscle::LowerLats, 0.20},
                {Muscle::TeresMajor, 0.10},
                {Muscle::BicepsLongHead, 0.10},
                {Muscle::BicepsShortHead, 0.10},
                {Muscle::Brachialis, 0.05},
                {Muscle::Rhomboids, 0.05},
                {Muscle::LowerTraps, 0.05},
                {Muscle::ForearmFlexors, 0.05}
             }),
        make("Lat Pulldown", ExerciseCategory::Back, false, 0.00, true,
             "cable", "Stang naar de borst trekken aan de kabel",
             {
                {Muscle::UpperLats, 0.35},
                {Muscle::LowerLats, 0.20},
                {Muscle::TeresMajor, 0.10},
                {Muscle::BicepsLongHead, 0.10},
                {Muscle::BicepsShortHead, 0.10},
                {Muscle::Rhomboids, 0.10},
                {Muscle::RearDeltoid, 0.05}
             }),
        make("Barbell Row", ExerciseCategory::Back, false, 0.00, true,
             "barbell", "Voorovergebogen roeien met een barbell",
             {
                {Muscle::MiddleTraps, 0.15},
                {Muscle::Rhomboids, 0.15},
                {Muscle::UpperLats, 0.15},
                {Muscle::LowerLats, 0.10},
                {Muscle::RearDeltoid, 0.15},
                {Muscle::SpinalErectors, 0.10},
                {Muscle::BicepsLongHead, 0.05},
                {Muscle::BicepsShortHead, 0.05},
                {Muscle::Brachialis, 0.05},
                {Muscle::TeresMajor, 0.05}
             }),
        make("Seated Cable Row", ExerciseCategory::Back, false, 0.00, true,
             "cable", "Zittend roeien aan de kabel",
             {
                {Muscle::MiddleTraps, 0.20},
                {Muscle::Rhomboids, 0.20},
                {Muscle::UpperLats, 0.15},
                {Muscle::LowerLats, 0.10},
                {Muscle::RearDeltoid, 0.15},
                {Muscle::BicepsLongHead, 0.05},
                {Muscle::BicepsShortHead, 0.05},
                {Muscle::Brachialis, 0.05},
                {Muscle::TeresMajor, 0.05}
             }),
        make("Shrug", ExerciseCategory::Back, false, 0.00, true,
             "dumbbell", "Schouders optrekken voor de bovenste trapezius",
             {
                {Muscle::UpperTraps, 0.80},
                {Muscle::MiddleTraps, 0.10},
                {Muscle::ForearmFlexors, 0.10}
             }),
        make("Barbell Curl", ExerciseCategory::Biceps, false, 0.00, true,
             "barbell", "Biceps curl met een barbell",
             {
                {Muscle::BicepsLongHead, 0.35},
                {Muscle::BicepsShortHead, 0.35},
                {Muscle::Brachialis, 0.20},
                {Muscle::Brachioradialis, 0.10}
             }),
        make("Hammer Curl", ExerciseCategory::Biceps, false, 0.00, true,
             "dumbbell", "Curl met neutrale greep",
             {
                {Muscle::Brachialis, 0.35},
                {Muscle::Brachioradialis, 0.30},
                {Muscle::BicepsLongHead, 0.20},
                {Muscle::BicepsShortHead, 0.15}
             }),
        make("Tricep Pushdown", ExerciseCategory::Triceps, false, 0.00, true,
             "cable", "Triceps naar beneden drukken aan de kabel",
             {
                {Muscle::TricepsLateralHead, 0.45},
                {Muscle::TricepsMedialHead, 0.30},
                {Muscle::TricepsLongHead, 0.25}
             }),
        make("Overhead Tricep Extension", ExerciseCategory::Triceps, false, 0.00, true,
             "dumbbell", "Triceps strekken boven het hoofd",
             {
                {Muscle::TricepsLongHead, 0.50},
                {Muscle::TricepsLateralHead, 0.25},
                {Muscle::TricepsMedialHead, 0.25}
             }),
        make("Squat", ExerciseCategory::Quadriceps, false, 0.00, true,
             "barbell", "Barbell back squat tot parallel",
             {
                {Muscle::RectusFemoris, 0.15},
                {Muscle::VastusLateralis, 0.20},
                {Muscle::VastusMedialis, 0.15},
                {Muscle::VastusIntermedius, 0.10},
                {Muscle::GluteusMaximus, 0.20},
                {Muscle::AdductorMagnus, 0.10},
                {Muscle::SpinalErectors, 0.10}
             }),
        make("Leg Press", ExerciseCategory::Quadriceps, false, 0.00, true,
             "machine", "Beenpers op de machine",
             {
                {Muscle::VastusLateralis, 0.25},
                {Muscle::VastusMedialis, 0.20},
                {Muscle::RectusFemoris, 0.15},
                {Muscle::VastusIntermedius, 0.15},
                {Muscle::GluteusMaximus, 0.15},
                {Muscle::AdductorMagnus, 0.10}
             }),
        make("Lunge", ExerciseCategory::Quadriceps, false, 0.00, true,
             "dumbbell", "Uitvalspas met dumbbells",
             {
                {Muscle::VastusLateralis, 0.20},
                {Muscle::VastusMedialis, 0.15},
                {Muscle::RectusFemoris, 0.15},
                {Muscle::GluteusMaximus, 0.30},
                {Muscle::GluteusMedius, 0.10},
                {Muscle::AdductorMagnus, 0.10}
             }),
        make("Leg Extension", ExerciseCategory::Quadriceps, false, 0.00, true,
             "machine", "Benen strekken op de machine, isolatie quadriceps",
             {
                {Muscle::RectusFemoris, 0.30},
                {Muscle::VastusLateralis, 0.25},
                {Muscle::VastusMedialis, 0.25},
                {Muscle::VastusIntermedius, 0.20}
             }),
        make("Romanian Deadlift", ExerciseCategory::Hamstrings, false, 0.00, true,
             "barbell", "Deadlift met bijna gestrekte benen voor de hamstrings",
             {
                {Muscle::BicepsFemoris, 0.25},
                {Muscle::Semitendinosus, 0.15},
                {Muscle::Semimembranosus, 0.15},
                {Muscle::GluteusMaximus, 0.25},
                {Muscle::SpinalErectors, 0.15},
                {Muscle::AdductorMagnus, 0.05}
             }),
        make("Leg Curl", ExerciseCategory::Hamstrings, false, 0.00, true,
             "machine", "Benen buigen op de machine, isolatie hamstrings",
             {
                {Muscle::BicepsFemoris, 0.40},
                {Muscle::Semitendinosus, 0.30},
                {Muscle::Semimembranosus, 0.25},
                {Muscle::Gastrocnemius, 0.05}
             }),
        make("Hip Thrust", ExerciseCategory::Glutes, false, 0.00, true,
             "barbell", "Heupen omhoog duwen met een barbell, voor de billen",
             {
                {Muscle::GluteusMaximus, 0.60},
                {Muscle::GluteusMedius, 0.10},
                {Muscle::BicepsFemoris, 0.10},
                {Muscle::Semitendinosus, 0.05},
                {Muscle::VastusLateralis, 0.10},
                {Muscle::AdductorMagnus, 0.05}
             }),
        make("Calf Raise", ExerciseCategory::Calves, false, 0.00, true,
             "machine", "Op de tenen staan voor de kuiten",
             {
                {Muscle::Gastrocnemius, 0.70},
                {Muscle::Soleus, 0.30}
             }),
        make("Crunch", ExerciseCategory::Abs, true, 0.30, true,
             "bodyweight", "Buikspieroefening liggend op de grond",
             {
                {Muscle::UpperAbs, 0.55},
                {Muscle::LowerAbs, 0.20},
                {Muscle::Obliques, 0.20},
                {Muscle::TransverseAbdominis, 0.05}
             }),
        make("Hanging Leg Raise", ExerciseCategory::Abs, true, 0.35, false,
             "pull-up bar", "Benen heffen hangend aan een stang",
             {
                {Muscle::LowerAbs, 0.40},
                {Muscle::UpperAbs, 0.15},
                {Muscle::Obliques, 0.15},
                {Muscle::RectusFemoris, 0.20},
                {Muscle::ForearmFlexors, 0.10}
             }),

        // Extra krachtoefeningen. Elke beschrijving legt stap voor stap uit hoe je de oefening goed
        // uitvoert, zodat je hem in de app kunt opzoeken als je twijfelt.
        make("Incline Dumbbell Press", ExerciseCategory::Chest, false, 0.00, true,
             "dumbbell",
             "Lig op een bank van 30-45 graden. Duw de dumbbells boven de borst omhoog en laat ze gecontroleerd zakken tot naast de borst.",
             {
                {Muscle::UpperChest, 0.45},
                {Muscle::MiddleChest, 0.20},
                {Muscle::FrontDeltoid, 0.20},
                {Muscle::TricepsLateralHead, 0.08},
                {Muscle::TricepsLongHead, 0.07}
             }),
        make("Chest Press Machine", ExerciseCategory::Chest, false, 0.00, true,
             "machine",
             "Zit rechtop met de handgrepen op borsthoogte. Duw naar voren tot de armen bijna gestrekt zijn en laat langzaam terugkomen.",
             {
                {Muscle::MiddleChest, 0.50},
                {Muscle::UpperChest, 0.15},
                {Muscle::LowerChest, 0.05},
                {Muscle::FrontDeltoid, 0.15},
                {Muscle::TricepsLateralHead, 0.15}
             }),
        make("Pec Deck", ExerciseCategory::Chest, false, 0.00, true,
             "machine",
             "Zit met de armen gespreid tegen de kussens. Breng de armen voor de borst samen, knijp kort en laat langzaam terug.",
             {
                {Muscle::MiddleChest, 0.55},
                {Muscle::UpperChest, 0.20},
                {Muscle::LowerChest, 0.10},
                {Muscle::FrontDeltoid, 0.15}
             }),
        make("Decline Bench Press", ExerciseCategory::Chest, false, 0.00, true,
             "barbell",
             "Lig op een aflopende bank met de voeten vast. Laat de halter zakken naar de onderkant van de borst en duw hem weer omhoog.",
             {
                {Muscle::LowerChest, 0.40},
                {Muscle::MiddleChest, 0.30},
                {Muscle::FrontDeltoid, 0.10},
                {Muscle::TricepsLateralHead, 0.10},
                {Muscle::TricepsLongHead, 0.10}
             }),
        make("Arnold Press", ExerciseCategory::Shoulders, false, 0.00, true,
             "dumbbell",
             "Begin met de dumbbells voor de schouders, handpalmen naar je toe. Draai de handen naar buiten terwijl je omhoog duwt.",
             {
                {Muscle::FrontDeltoid, 0.45},
                {Muscle::SideDeltoid, 0.30},
                {Muscle::TricepsLateralHead, 0.15},
                {Muscle::UpperTraps, 0.10}
             }),
        make("Rear Delt Fly", ExerciseCategory::Shoulders, false, 0.00, true,
             "dumbbell",
             "Buig voorover met een rechte rug. Hef de dumbbells zijwaarts tot schouderhoogte met licht gebogen ellebogen.",
             {
                {Muscle::RearDeltoid, 0.55},
                {Muscle::Rhomboids, 0.20},
                {Muscle::MiddleTraps, 0.20},
                {Muscle::TeresMinor, 0.05}
             }),
        make("Upright Row", ExerciseCategory::Shoulders, false, 0.00, true,
             "barbell",
             "Houd de halter met een schouderbrede greep. Trek hem langs het lichaam omhoog tot onder de borst, ellebogen boven de handen.",
             {
                {Muscle::SideDeltoid, 0.40},
                {Muscle::UpperTraps, 0.35},
                {Muscle::FrontDeltoid, 0.15},
                {Muscle::BicepsShortHead, 0.10}
             }),
        make("Front Raise", ExerciseCategory::Shoulders, false, 0.00, true,
             "dumbbell",
             "Sta rechtop met de dumbbells voor de bovenbenen. Hef ze met gestrekte armen naar voren tot schouderhoogte.",
             {
                {Muscle::FrontDeltoid, 0.70},
                {Muscle::UpperChest, 0.15},
                {Muscle::SideDeltoid, 0.15}
             }),
        make("Chin Up", ExerciseCategory::Back, true, 0.95, true,
             "pull-up bar",
             "Hang aan de stang met de handpalmen naar je toe. Trek jezelf op tot de kin boven de stang en zak gecontroleerd.",
             {
                {Muscle::LowerLats, 0.30},
                {Muscle::UpperLats, 0.20},
                {Muscle::BicepsShortHead, 0.20},
                {Muscle::BicepsLongHead, 0.10},
                {Muscle::Brachialis, 0.10},
                {Muscle::TeresMajor, 0.10}
             }),
        make("Dumbbell Row", ExerciseCategory::Back, false, 0.00, true,
             "dumbbell",
             "Steun met één hand en knie op een bank. Trek de dumbbell naar de heup en laat hem gestrekt zakken.",
             {
                {Muscle::UpperLats, 0.30},
                {Muscle::LowerLats, 0.20},
                {Muscle::Rhomboids, 0.15},
                {Muscle::MiddleTraps, 0.15},
                {Muscle::RearDeltoid, 0.10},
                {Muscle::BicepsLongHead, 0.10}
             }),
        make("T-Bar Row", ExerciseCategory::Back, false, 0.00, true,
             "barbell",
             "Sta over de T-bar met een rechte rug, licht gebogen knieën. Trek de handgreep naar de borst en knijp de schouderbladen samen.",
             {
                {Muscle::MiddleTraps, 0.25},
                {Muscle::Rhomboids, 0.20},
                {Muscle::UpperLats, 0.25},
                {Muscle::RearDeltoid, 0.10},
                {Muscle::SpinalErectors, 0.10},
                {Muscle::BicepsLongHead, 0.10}
             }),
        make("Straight Arm Pulldown", ExerciseCategory::Back, false, 0.00, true,
             "cable",
             "Sta voor de kabel met gestrekte armen. Duw de stang in een boog naar de bovenbenen en laat langzaam terug.",
             {
                {Muscle::UpperLats, 0.40},
                {Muscle::LowerLats, 0.35},
                {Muscle::TeresMajor, 0.15},
                {Muscle::TricepsLongHead, 0.10}
             }),
        make("Back Extension", ExerciseCategory::Back, true, 0.50, true,
             "roman chair",
             "Lig met de heupen op de bank en de voeten vast. Buig voorover en kom omhoog tot het lichaam één rechte lijn is, niet verder.",
             {
                {Muscle::SpinalErectors, 0.55},
                {Muscle::GluteusMaximus, 0.25},
                {Muscle::BicepsFemoris, 0.10},
                {Muscle::Semitendinosus, 0.10}
             }),
        make("Good Morning", ExerciseCategory::Back, false, 0.00, true,
             "barbell",
             "Halter op de bovenrug, knieën licht gebogen. Buig vanuit de heupen voorover met een rechte rug en kom weer omhoog.",
             {
                {Muscle::SpinalErectors, 0.35},
                {Muscle::BicepsFemoris, 0.20},
                {Muscle::Semitendinosus, 0.15},
                {Muscle::GluteusMaximus, 0.30}
             }),
        make("Preacher Curl", ExerciseCategory::Biceps, false, 0.00, true,
             "ez-bar",
             "Leg de bovenarmen op het kussen. Krul de stang omhoog en laat hem langzaam zakken tot de armen bijna gestrekt zijn.",
             {
                {Muscle::BicepsShortHead, 0.50},
                {Muscle::BicepsLongHead, 0.25},
                {Muscle::Brachialis, 0.25}
             }),
        make("Incline Dumbbell Curl", ExerciseCategory::Biceps, false, 0.00, true,
             "dumbbell",
             "Lig achterover op een schuine bank met de armen hangend. Krul de dumbbells omhoog zonder de ellebogen naar voren te bewegen.",
             {
                {Muscle::BicepsLongHead, 0.55},
                {Muscle::BicepsShortHead, 0.25},
                {Muscle::Brachialis, 0.10},
                {Muscle::Brachioradialis, 0.10}
             }),
        make("Cable Curl", ExerciseCategory::Biceps, false, 0.00, true,
             "cable",
             "Sta voor de lage kabel. Krul de stang naar de schouders met de ellebogen naast het lichaam.",
             {
                {Muscle::BicepsShortHead, 0.40},
                {Muscle::BicepsLongHead, 0.35},
                {Muscle::Brachialis, 0.15},
                {Muscle::Brachioradialis, 0.10}
             }),
        make("Skull Crusher", ExerciseCategory::Triceps, false, 0.00, true,
             "ez-bar",
             "Lig op een bank met de halter boven de borst. Buig alleen de ellebogen en laat de halter naar het voorhoofd zakken, strek daarna.",
             {
                {Muscle::TricepsLongHead, 0.45},
                {Muscle::TricepsLateralHead, 0.30},
                {Muscle::TricepsMedialHead, 0.25}
             }),
        make("Close Grip Bench Press", ExerciseCategory::Triceps, false, 0.00, true,
             "barbell",
             "Bankdrukken met de handen op schouderbreedte. Houd de ellebogen dicht langs het lichaam.",
             {
                {Muscle::TricepsLateralHead, 0.25},
                {Muscle::TricepsLongHead, 0.20},
                {Muscle::TricepsMedialHead, 0.15},
                {Muscle::MiddleChest, 0.25},
                {Muscle::FrontDeltoid, 0.15}
             }),
        make("Wrist Curl", ExerciseCategory::Forearms, false, 0.00, true,
             "dumbbell",
             "Leg de onderarmen op de bovenbenen, handpalmen omhoog. Buig alleen de polsen omhoog en laat langzaam zakken.",
             {
                {Muscle::ForearmFlexors, 0.85},
                {Muscle::Brachioradialis, 0.15}
             }),
        make("Reverse Wrist Curl", ExerciseCategory::Forearms, false, 0.00, true,
             "dumbbell",
             "Zoals de wrist curl, maar met de handpalmen naar beneden. Gebruik een licht gewicht.",
             {
                {Muscle::ForearmExtensors, 0.80},
                {Muscle::Brachioradialis, 0.20}
             }),
        make("Front Squat", ExerciseCategory::Quadriceps, false, 0.00, true,
             "barbell",
             "Halter voor op de schouders, ellebogen hoog. Zak recht naar beneden tot de bovenbenen horizontaal zijn en duw op.",
             {
                {Muscle::VastusLateralis, 0.20},
                {Muscle::VastusMedialis, 0.20},
                {Muscle::RectusFemoris, 0.15},
                {Muscle::VastusIntermedius, 0.10},
                {Muscle::GluteusMaximus, 0.20},
                {Muscle::SpinalErectors, 0.10},
                {Muscle::UpperAbs, 0.05}
             }),
        make("Bulgarian Split Squat", ExerciseCategory::Quadriceps, true, 0.80, true,
             "dumbbell",
             "Zet de achterste voet op een bank. Zak met het voorste been tot de knie bijna de grond raakt en duw omhoog.",
             {
                {Muscle::VastusLateralis, 0.20},
                {Muscle::VastusMedialis, 0.15},
                {Muscle::RectusFemoris, 0.10},
                {Muscle::GluteusMaximus, 0.30},
                {Muscle::GluteusMedius, 0.10},
                {Muscle::AdductorMagnus, 0.15}
             }),
        make("Goblet Squat", ExerciseCategory::Quadriceps, false, 0.00, true,
             "dumbbell",
             "Houd een dumbbell rechtop voor de borst. Zak tussen de knieën door met een rechte rug en kom omhoog.",
             {
                {Muscle::VastusLateralis, 0.20},
                {Muscle::VastusMedialis, 0.20},
                {Muscle::RectusFemoris, 0.15},
                {Muscle::GluteusMaximus, 0.25},
                {Muscle::AdductorMagnus, 0.10},
                {Muscle::TransverseAbdominis, 0.10}
             }),
        make("Hack Squat", ExerciseCategory::Quadriceps, false, 0.00, true,
             "machine",
             "Sta met de rug tegen het kussen, voeten op schouderbreedte. Zak diep en duw via de hielen terug.",
             {
                {Muscle::VastusLateralis, 0.30},
                {Muscle::VastusMedialis, 0.25},
                {Muscle::RectusFemoris, 0.15},
                {Muscle::VastusIntermedius, 0.10},
                {Muscle::GluteusMaximus, 0.20}
             }),
        make("Step Up", ExerciseCategory::Quadriceps, true, 0.90, true,
             "box",
             "Zet één voet op een kist op kniehoogte. Duw jezelf omhoog met dat been, zonder af te zetten met het andere.",
             {
                {Muscle::VastusLateralis, 0.20},
                {Muscle::VastusMedialis, 0.15},
                {Muscle::RectusFemoris, 0.10},
                {Muscle::GluteusMaximus, 0.35},
                {Muscle::GluteusMedius, 0.10},
                {Muscle::Gastrocnemius, 0.10}
             }),
        make("Glute Bridge", ExerciseCategory::Glutes, true, 0.40, true,
             "bodyweight",
             "Lig op de rug met de knieën gebogen. Duw het bekken omhoog tot een rechte lijn van knie tot schouder en knijp de billen.",
             {
                {Muscle::GluteusMaximus, 0.60},
                {Muscle::BicepsFemoris, 0.15},
                {Muscle::Semitendinosus, 0.10},
                {Muscle::SpinalErectors, 0.15}
             }),
        make("Hip Abduction Machine", ExerciseCategory::Glutes, false, 0.00, true,
             "machine",
             "Zit in de machine met de kussens aan de buitenkant van de knieën. Duw de benen uit elkaar en laat langzaam terug.",
             {
                {Muscle::GluteusMedius, 0.50},
                {Muscle::GluteusMinimus, 0.25},
                {Muscle::TensorFasciaeLatae, 0.25}
             }),
        make("Hip Adduction Machine", ExerciseCategory::Hamstrings, false, 0.00, true,
             "machine",
             "Zit in de machine met de kussens aan de binnenkant van de knieën. Duw de benen naar elkaar toe.",
             {
                {Muscle::AdductorMagnus, 0.45},
                {Muscle::AdductorLongus, 0.35},
                {Muscle::AdductorBrevis, 0.20}
             }),
        make("Nordic Hamstring Curl", ExerciseCategory::Hamstrings, true, 0.70, false,
             "bodyweight",
             "Kniel met de enkels vast. Laat het lichaam zo langzaam mogelijk voorover zakken en vang jezelf op met de handen.",
             {
                {Muscle::BicepsFemoris, 0.40},
                {Muscle::Semitendinosus, 0.35},
                {Muscle::Semimembranosus, 0.25}
             }),
        make("Seated Calf Raise", ExerciseCategory::Calves, false, 0.00, true,
             "machine",
             "Zit met de knieën onder het kussen en de voorvoeten op het blok. Duw de hielen omhoog en laat ze diep zakken.",
             {
                {Muscle::Soleus, 0.70},
                {Muscle::Gastrocnemius, 0.30}
             }),
        make("Plank", ExerciseCategory::Abs, true, 0.10, true,
             "bodyweight",
             "Steun op de onderarmen en tenen. Houd het lichaam recht van hoofd tot hielen en span de buik aan. Herhalingen = seconden.",
             {
                {Muscle::TransverseAbdominis, 0.40},
                {Muscle::UpperAbs, 0.20},
                {Muscle::LowerAbs, 0.15},
                {Muscle::Obliques, 0.15},
                {Muscle::FrontDeltoid, 0.10}
             }),
        make("Russian Twist", ExerciseCategory::Abs, true, 0.20, true,
             "bodyweight",
             "Zit met de voeten van de grond en leun iets achterover. Draai het bovenlichaam van links naar rechts. Elke draai is één herhaling.",
             {
                {Muscle::Obliques, 0.60},
                {Muscle::UpperAbs, 0.20},
                {Muscle::LowerAbs, 0.10},
                {Muscle::TransverseAbdominis, 0.10}
             }),
        make("Cable Crunch", ExerciseCategory::Abs, false, 0.00, true,
             "cable",
             "Kniel voor de hoge kabel met het touw naast het hoofd. Rol het bovenlichaam naar beneden met de buikspieren.",
             {
                {Muscle::UpperAbs, 0.55},
                {Muscle::LowerAbs, 0.25},
                {Muscle::Obliques, 0.20}
             }),
        make("Ab Wheel Rollout", ExerciseCategory::Abs, true, 0.50, false,
             "ab wheel",
             "Kniel met het buikwiel voor je. Rol naar voren zo ver als je met een rechte rug kunt en trek terug met de buik.",
             {
                {Muscle::UpperAbs, 0.30},
                {Muscle::LowerAbs, 0.25},
                {Muscle::TransverseAbdominis, 0.25},
                {Muscle::UpperLats, 0.10},
                {Muscle::Obliques, 0.10}
             }),
        make("Neck Curl", ExerciseCategory::Neck, false, 0.00, true,
             "plate",
             "Lig op een bank met het hoofd over de rand en een schijf op het voorhoofd. Buig het hoofd langzaam naar de borst. Gebruik een licht gewicht.",
             {
                {Muscle::NeckFlexors, 1.00}
             }),
        make("Neck Extension", ExerciseCategory::Neck, false, 0.00, true,
             "plate",
             "Lig op de buik met het hoofd over de rand en een schijf op het achterhoofd. Strek het hoofd langzaam naar achteren.",
             {
                {Muscle::NeckExtensors, 0.80},
                {Muscle::UpperTraps, 0.20}
             }),
        make("Cable Lateral Raise", ExerciseCategory::Shoulders, false, 0.00, true,
             "cable",
             "Sta zijwaarts naast een lage kabel en pak de handgreep met de verre hand. Hef de arm zijwaarts tot schouderhoogte met een lichte buiging in de elleboog. Laat gecontroleerd zakken.",
             {
                {Muscle::SideDeltoid, 0.75},
                {Muscle::UpperTraps, 0.15},
                {Muscle::FrontDeltoid, 0.10}
             }),
        make("Dumbbell Shoulder Press", ExerciseCategory::Shoulders, false, 0.00, true,
             "dumbbell",
             "Zit rechtop met een dumbbell op elke schouder. Duw ze recht omhoog tot de armen bijna gestrekt zijn en laat ze langzaam terugzakken tot oorhoogte.",
             {
                {Muscle::FrontDeltoid, 0.40},
                {Muscle::SideDeltoid, 0.25},
                {Muscle::TricepsLateralHead, 0.15},
                {Muscle::TricepsLongHead, 0.10},
                {Muscle::UpperChest, 0.10}
             }),
        make("Machine Shoulder Press", ExerciseCategory::Shoulders, false, 0.00, true,
             "machine",
             "Zit met je rug tegen het kussen en de handgrepen op schouderhoogte. Duw omhoog tot de armen bijna gestrekt zijn en laat gecontroleerd zakken.",
             {
                {Muscle::FrontDeltoid, 0.40},
                {Muscle::SideDeltoid, 0.25},
                {Muscle::TricepsLateralHead, 0.15},
                {Muscle::TricepsLongHead, 0.10},
                {Muscle::UpperChest, 0.10}
             }),
        make("Landmine Press", ExerciseCategory::Shoulders, false, 0.00, true,
             "barbell + landmine",
             "Zet het ene uiteinde van een stang in een hoek en houd het andere uiteinde bij je schouder. Duw de stang schuin omhoog tot je arm gestrekt is. Dit is vriendelijk voor de schouder.",
             {
                {Muscle::FrontDeltoid, 0.35},
                {Muscle::UpperChest, 0.25},
                {Muscle::SerratusAnterior, 0.15},
                {Muscle::TricepsLongHead, 0.15},
                {Muscle::SideDeltoid, 0.10}
             }),
        make("Cuban Press", ExerciseCategory::Shoulders, false, 0.00, true,
             "dumbbell",
             "Houd lichte dumbbells voor je, ellebogen op schouderhoogte. Trek de ellebogen op tot de onderarmen verticaal staan (rotatie naar buiten), druk dan omhoog. Gebruik een heel licht gewicht.",
             {
                {Muscle::RearDeltoid, 0.30},
                {Muscle::SideDeltoid, 0.25},
                {Muscle::TeresMinor, 0.20},
                {Muscle::FrontDeltoid, 0.15},
                {Muscle::UpperTraps, 0.10}
             }),
        make("Prone Y Raise", ExerciseCategory::Shoulders, false, 0.00, true,
             "dumbbell, bank",
             "Lig op je buik op een schuine bank met lichte dumbbells. Hef de armen in een Y-vorm omhoog met de duimen naar het plafond. Knijp de schouderbladen naar beneden.",
             {
                {Muscle::LowerTraps, 0.45},
                {Muscle::MiddleTraps, 0.20},
                {Muscle::RearDeltoid, 0.20},
                {Muscle::SideDeltoid, 0.15}
             }),
        make("Reverse Pec Deck", ExerciseCategory::Shoulders, false, 0.00, true,
             "machine",
             "Zit met je borst tegen het kussen en pak de handgrepen. Trek de armen met een lichte buiging naar achteren en knijp de schouderbladen samen.",
             {
                {Muscle::RearDeltoid, 0.60},
                {Muscle::Rhomboids, 0.20},
                {Muscle::MiddleTraps, 0.20}
             }),
        make("Pendlay Row", ExerciseCategory::Back, false, 0.00, true,
             "barbell",
             "Buig voorover met een vlakke rug, de stang ligt op de grond. Trek de stang explosief naar je onderste borst en zet hem na elke herhaling weer neer.",
             {
                {Muscle::UpperLats, 0.25},
                {Muscle::MiddleTraps, 0.20},
                {Muscle::Rhomboids, 0.20},
                {Muscle::SpinalErectors, 0.15},
                {Muscle::RearDeltoid, 0.10},
                {Muscle::BicepsLongHead, 0.10}
             }),
        make("Inverted Row", ExerciseCategory::Back, true, 0.55, true,
             "stang op heuphoogte",
             "Lig onder een stang, grijp hem schouderbreed en houd je lichaam recht. Trek je borst naar de stang en laat langzaam zakken.",
             {
                {Muscle::UpperLats, 0.30},
                {Muscle::MiddleTraps, 0.20},
                {Muscle::Rhomboids, 0.20},
                {Muscle::RearDeltoid, 0.10},
                {Muscle::BicepsLongHead, 0.10},
                {Muscle::BicepsShortHead, 0.10}
             }),
        make("Farmer's Walk", ExerciseCategory::Forearms, false, 0.00, true,
             "dumbbell of kettlebell",
             "Pak in elke hand een zwaar gewicht en loop rechtop met korte, stabiele stappen. Houd je schouders laag en je buik aangespannen. Herhalingen = stappen.",
             {
                {Muscle::ForearmFlexors, 0.30},
                {Muscle::UpperTraps, 0.25},
                {Muscle::SpinalErectors, 0.20},
                {Muscle::ForearmExtensors, 0.15},
                {Muscle::Obliques, 0.10}
             }),
        make("Neck Lateral Flexion", ExerciseCategory::Neck, false, 0.00, true,
             "band of lichte schijf",
             "Zit of lig op je zij met het hoofd boven de rand van een bank. Buig het hoofd langzaam zijwaarts omhoog tegen een lichte weerstand. Heel licht beginnen.",
             {
                {Muscle::NeckFlexors, 0.60},
                {Muscle::UpperTraps, 0.25},
                {Muscle::NeckExtensors, 0.15}
             }),
        make("Concentration Curl", ExerciseCategory::Biceps, false, 0.00, true,
             "dumbbell",
             "Zit met je elleboog tegen de binnenkant van je bovenbeen. Krul de dumbbell omhoog zonder je bovenarm te bewegen en laat langzaam zakken.",
             {
                {Muscle::BicepsShortHead, 0.40},
                {Muscle::BicepsLongHead, 0.35},
                {Muscle::Brachialis, 0.15},
                {Muscle::Brachioradialis, 0.10}
             }),
        make("Dumbbell Fly", ExerciseCategory::Chest, false, 0.00, true,
             "dumbbell, bank",
             "Lig op een bank met de dumbbells boven je borst. Open de armen met een lichte buiging in de ellebogen tot je rek voelt en haal ze in een boog weer samen.",
             {
                {Muscle::MiddleChest, 0.50},
                {Muscle::UpperChest, 0.25},
                {Muscle::FrontDeltoid, 0.15},
                {Muscle::BicepsShortHead, 0.10}
             }),
        make("Diamond Push Up", ExerciseCategory::Triceps, true, 0.64, true,
             "bodyweight",
             "Ga in push-upstand met de handen dicht bij elkaar onder je borst (duimen en wijsvingers vormen een ruit). Zak gecontroleerd en duw omhoog.",
             {
                {Muscle::TricepsLateralHead, 0.30},
                {Muscle::TricepsMedialHead, 0.25},
                {Muscle::MiddleChest, 0.20},
                {Muscle::TricepsLongHead, 0.15},
                {Muscle::FrontDeltoid, 0.10}
             }),
        make("Sumo Deadlift", ExerciseCategory::Glutes, false, 0.00, true,
             "barbell",
             "Sta met een brede stand en de tenen naar buiten. Pak de stang tussen de benen, houd je rug vlak en duw de vloer weg tot je rechtop staat.",
             {
                {Muscle::GluteusMaximus, 0.30},
                {Muscle::AdductorMagnus, 0.20},
                {Muscle::VastusLateralis, 0.15},
                {Muscle::SpinalErectors, 0.15},
                {Muscle::VastusMedialis, 0.10},
                {Muscle::BicepsFemoris, 0.10}
             }),
        make("Walking Lunge", ExerciseCategory::Quadriceps, false, 0.00, true,
             "dumbbell",
             "Zet een grote stap naar voren en zak tot beide knieën 90 graden zijn. Duw af met de voorste voet en stap meteen door met het andere been.",
             {
                {Muscle::GluteusMaximus, 0.30},
                {Muscle::RectusFemoris, 0.20},
                {Muscle::VastusLateralis, 0.20},
                {Muscle::VastusMedialis, 0.15},
                {Muscle::BicepsFemoris, 0.15}
             }),
        make("Seated Leg Curl", ExerciseCategory::Hamstrings, false, 0.00, true,
             "machine",
             "Zit met de kussens boven je enkels. Buig je knieën en trek de hielen onder je naar achteren, laat daarna langzaam terug.",
             {
                {Muscle::BicepsFemoris, 0.40},
                {Muscle::Semitendinosus, 0.30},
                {Muscle::Semimembranosus, 0.25},
                {Muscle::Gastrocnemius, 0.05}
             }),
        make("Cable Kickback", ExerciseCategory::Glutes, false, 0.00, true,
             "cable, enkelband",
             "Maak de enkelband vast aan een lage kabel en steun met je handen. Trap het been gestrekt naar achteren en knijp de bil bovenin.",
             {
                {Muscle::GluteusMaximus, 0.75},
                {Muscle::BicepsFemoris, 0.15},
                {Muscle::Semitendinosus, 0.10}
             }),
        make("Reverse Crunch", ExerciseCategory::Abs, true, 0.30, false,
             "bodyweight",
             "Lig op je rug met de knieën gebogen boven de heupen. Rol het bekken van de grond richting je borst en laat langzaam terug.",
             {
                {Muscle::LowerAbs, 0.60},
                {Muscle::UpperAbs, 0.20},
                {Muscle::Obliques, 0.20}
             }),
        make("Cable Woodchop", ExerciseCategory::Abs, false, 0.00, true,
             "cable",
             "Sta zijwaarts naast een hoge kabel. Trek het touw diagonaal naar beneden en draai vanuit je romp, met gestrekte armen. Wissel van kant.",
             {
                {Muscle::Obliques, 0.55},
                {Muscle::UpperAbs, 0.15},
                {Muscle::TransverseAbdominis, 0.15},
                {Muscle::FrontDeltoid, 0.15}
             }),
        make("Side Plank", ExerciseCategory::Abs, true, 0.40, false,
             "bodyweight",
             "Lig op je zij en steun op je onderarm. Duw je heupen omhoog tot je lichaam een rechte lijn is en houd vast. Herhalingen = seconden.",
             {
                {Muscle::Obliques, 0.55},
                {Muscle::TransverseAbdominis, 0.25},
                {Muscle::GluteusMedius, 0.20}
             })
        };

    // Fysio-oefeningen, stretches en cardio staan in eigen bestanden (RecoveryDatabase en
    // CardioDatabase), zodat deze lijst over krachttraining overzichtelijk blijft. Hier voegen we
    // ze achteraan toe.
    for (const auto& list : {RecoveryDatabase::getPhysioExercises(),
                             RecoveryDatabase::getStretchExercises(),
                             CardioDatabase::getCardioExercises()})
    {
        all.insert(all.end(), list.begin(), list.end());
    }
    return all;
}

// Sorteert op hoeveel procent van de oefening op deze spier komt (muscleActivation).
std::vector<ExerciseDefinition> ExerciseDatabase::bestFor(Muscle muscle, ExerciseType type, std::size_t count)
{
    std::vector<std::pair<double, ExerciseDefinition>> found;
    for (const ExerciseDefinition& exercise : getAllExercises())
    {
        const auto& activation = exercise.getMuscleActivation();
        const auto it = activation.find(muscle);
        if (typeOf(exercise.getCategory()) == type && it != activation.end() && it->second > 0.0)
        {
            found.emplace_back(it->second, exercise);
        }
    }
    std::stable_sort(found.begin(), found.end(), [](const auto& a, const auto& b) { return a.first > b.first; });

    std::vector<ExerciseDefinition> best;
    for (std::size_t i = 0; i < found.size() && i < count; ++i)
    {
        best.push_back(found[i].second);
    }
    return best;
}
}
