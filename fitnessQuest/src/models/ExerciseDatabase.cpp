#include "ExerciseDatabase.h"
#include "ExerciseCategory.h"
#include "ExerciseDefinition.h"

namespace fq
{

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
    return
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
             })
        };
}
}
