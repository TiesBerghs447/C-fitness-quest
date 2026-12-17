#include "CardioDatabase.h"
#include "ExerciseDatabase.h"
#include "ExerciseCategory.h"

namespace fq
{
std::vector<ExerciseDefinition> CardioDatabase::getCardioExercises()
{
    return {
        ExerciseDatabase::make("Treadmill Run", ExerciseCategory::Running, true, 0.50, false,
                             "loopband",
                             "Loop met een rustig tempo dat je kunt volhouden en land onder je lichaam, niet ver voor je.",
                             {
                                {Muscle::RectusFemoris, 0.20},
                                {Muscle::GluteusMaximus, 0.20},
                                {Muscle::VastusLateralis, 0.15},
                                {Muscle::BicepsFemoris, 0.15},
                                {Muscle::Gastrocnemius, 0.15},
                                {Muscle::Soleus, 0.15}
                             }),
        ExerciseDatabase::make("Interval Sprints", ExerciseCategory::Running, true, 0.60, false,
                             "buiten of loopband",
                             "Wissel 30 seconden sprinten af met 60 seconden rustig lopen of wandelen.",
                             {
                                {Muscle::GluteusMaximus, 0.25},
                                {Muscle::BicepsFemoris, 0.20},
                                {Muscle::RectusFemoris, 0.20},
                                {Muscle::VastusLateralis, 0.15},
                                {Muscle::Gastrocnemius, 0.20}
                             }),
        ExerciseDatabase::make("Brisk Walk", ExerciseCategory::Walking, true, 0.30, false,
                             "geen",
                             "Loop stevig door met een rechte rug en zwaaiende armen. Je moet nog kunnen praten, maar buiten adem raken is niet erg.",
                             {
                                {Muscle::GluteusMaximus, 0.25},
                                {Muscle::Gastrocnemius, 0.20},
                                {Muscle::Soleus, 0.20},
                                {Muscle::BicepsFemoris, 0.15},
                                {Muscle::VastusLateralis, 0.10},
                                {Muscle::RectusFemoris, 0.10}
                             }),
        ExerciseDatabase::make("Treadmill Walk", ExerciseCategory::Walking, true, 0.30, false,
                             "loopband",
                             "Loop stevig door op de loopband zonder je vast te houden. Zet er een helling op als je het zwaarder wilt maken en vul die in bij Helling.",
                             {
                                {Muscle::GluteusMaximus, 0.25},
                                {Muscle::Gastrocnemius, 0.20},
                                {Muscle::Soleus, 0.20},
                                {Muscle::BicepsFemoris, 0.15},
                                {Muscle::VastusLateralis, 0.10},
                                {Muscle::RectusFemoris, 0.10}
                             }),
        ExerciseDatabase::make("Incline Walk", ExerciseCategory::Walking, true, 0.40, false,
                             "loopband",
                             "Zet de loopband op 8-12 procent helling (vul die in bij Helling) en loop rustig door zonder je vast te houden.",
                             {
                                {Muscle::GluteusMaximus, 0.30},
                                {Muscle::Gastrocnemius, 0.20},
                                {Muscle::Soleus, 0.20},
                                {Muscle::BicepsFemoris, 0.15},
                                {Muscle::VastusLateralis, 0.15}
                             }),
        ExerciseDatabase::make("Stationary Bike", ExerciseCategory::Cycling, true, 0.40, false,
                             "hometrainer",
                             "Stel de zadelhoogte zo in dat je knie bijna gestrekt is. Trap met een rustig tempo.",
                             {
                                {Muscle::VastusLateralis, 0.25},
                                {Muscle::VastusMedialis, 0.20},
                                {Muscle::GluteusMaximus, 0.20},
                                {Muscle::RectusFemoris, 0.15},
                                {Muscle::BicepsFemoris, 0.10},
                                {Muscle::Gastrocnemius, 0.10}
                             }),
        ExerciseDatabase::make("Spinning Intervals", ExerciseCategory::Cycling, true, 0.55, false,
                             "spinningfiets",
                             "Wissel 1 minuut zwaar trappen af met 2 minuten rustig.",
                             {
                                {Muscle::VastusLateralis, 0.25},
                                {Muscle::VastusMedialis, 0.20},
                                {Muscle::GluteusMaximus, 0.25},
                                {Muscle::RectusFemoris, 0.15},
                                {Muscle::Gastrocnemius, 0.15}
                             }),
        ExerciseDatabase::make("Swimming Laps", ExerciseCategory::Swimming, true, 0.40, false,
                             "zwembad",
                             "Zwem banen op een rustig tempo met een goede ademhaling. Wissel eventueel van slag.",
                             {
                                {Muscle::UpperLats, 0.30},
                                {Muscle::TricepsLongHead, 0.15},
                                {Muscle::FrontDeltoid, 0.15},
                                {Muscle::RearDeltoid, 0.10},
                                {Muscle::UpperAbs, 0.10},
                                {Muscle::GluteusMaximus, 0.10},
                                {Muscle::RectusFemoris, 0.10}
                             }),
        ExerciseDatabase::make("Rowing Machine", ExerciseCategory::OtherCardio, true, 0.50, false,
                             "roeimachine",
                             "Duw eerst met je benen, leun dan licht achterover en trek de handgreep naar je onderbuik. Keer de beweging om.",
                             {
                                {Muscle::UpperLats, 0.25},
                                {Muscle::SpinalErectors, 0.15},
                                {Muscle::GluteusMaximus, 0.15},
                                {Muscle::RectusFemoris, 0.15},
                                {Muscle::Rhomboids, 0.10},
                                {Muscle::BicepsLongHead, 0.10},
                                {Muscle::BicepsFemoris, 0.10}
                             }),
        ExerciseDatabase::make("Elliptical", ExerciseCategory::OtherCardio, true, 0.40, false,
                             "crosstrainer",
                             "Sta rechtop en houd de handgrepen vast. Beweeg soepel en duw af met je hielen.",
                             {
                                {Muscle::GluteusMaximus, 0.25},
                                {Muscle::VastusLateralis, 0.20},
                                {Muscle::RectusFemoris, 0.15},
                                {Muscle::BicepsFemoris, 0.15},
                                {Muscle::Gastrocnemius, 0.15},
                                {Muscle::UpperLats, 0.10}
                             }),
        ExerciseDatabase::make("Jump Rope", ExerciseCategory::OtherCardio, true, 0.50, false,
                             "springtouw",
                             "Spring met kleine sprongen vanuit je enkels en draai het touw met je polsen.",
                             {
                                {Muscle::Gastrocnemius, 0.30},
                                {Muscle::Soleus, 0.20},
                                {Muscle::RectusFemoris, 0.15},
                                {Muscle::UpperAbs, 0.15},
                                {Muscle::ForearmFlexors, 0.10},
                                {Muscle::FrontDeltoid, 0.10}
                             }),
        ExerciseDatabase::make("Stair Climber", ExerciseCategory::OtherCardio, true, 0.50, false,
                             "stairmaster",
                             "Loop rechtop de traptreden op zonder te leunen op de leuning.",
                             {
                                {Muscle::GluteusMaximus, 0.35},
                                {Muscle::VastusLateralis, 0.20},
                                {Muscle::RectusFemoris, 0.15},
                                {Muscle::Gastrocnemius, 0.15},
                                {Muscle::Soleus, 0.15}
                             }),
        ExerciseDatabase::make("Burpees", ExerciseCategory::OtherCardio, true, 0.70, false,
                             "bodyweight",
                             "Ga van staan naar plank, doe een push-up, spring met je voeten naar je handen en spring omhoog.",
                             {
                                {Muscle::MiddleChest, 0.15},
                                {Muscle::FrontDeltoid, 0.10},
                                {Muscle::TricepsLongHead, 0.10},
                                {Muscle::UpperAbs, 0.10},
                                {Muscle::GluteusMaximus, 0.20},
                                {Muscle::RectusFemoris, 0.20},
                                {Muscle::Gastrocnemius, 0.15}
                             }),
        ExerciseDatabase::make("Mountain Climbers", ExerciseCategory::OtherCardio, true, 0.50, false,
                             "bodyweight",
                             "Sta in plankhouding en trek om en om een knie snel naar je borst. Houd je heupen laag.",
                             {
                                {Muscle::LowerAbs, 0.30},
                                {Muscle::RectusFemoris, 0.20},
                                {Muscle::FrontDeltoid, 0.15},
                                {Muscle::UpperAbs, 0.15},
                                {Muscle::Obliques, 0.10},
                                {Muscle::GluteusMaximus, 0.10}
                             })
    };
}
}
