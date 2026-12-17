#include "RecoveryDatabase.h"
#include "ExerciseDatabase.h"
#include "ExerciseCategory.h"

namespace fq
{
// Fysio: rustige oefeningen voor knie, heup, schouder, rug, nek en achillespees.
std::vector<ExerciseDefinition> RecoveryDatabase::getPhysioExercises()
{
    return {
        ExerciseDatabase::make("Clamshell", ExerciseCategory::Physio, true, 0.05, false,
                             "band",
                             "Lig op je zij met de knieën gebogen en een band erom. Houd de voeten tegen elkaar en open de bovenste knie. 2-3 sets van 15. Goed bij knie- en heupklachten.",
                             {
                                {Muscle::GluteusMedius, 0.60},
                                {Muscle::GluteusMinimus, 0.25},
                                {Muscle::TensorFasciaeLatae, 0.15}
                             }),
        ExerciseDatabase::make("Bird Dog", ExerciseCategory::Physio, true, 0.10, false,
                             "bodyweight",
                             "Zit op handen en knieën met een rechte rug. Strek tegelijk de linkerarm en het rechterbeen, houd 2 seconden vast en wissel. Goed voor een stabiele onderrug.",
                             {
                                {Muscle::SpinalErectors, 0.35},
                                {Muscle::GluteusMaximus, 0.25},
                                {Muscle::TransverseAbdominis, 0.25},
                                {Muscle::RearDeltoid, 0.15}
                             }),
        ExerciseDatabase::make("Dead Bug", ExerciseCategory::Physio, true, 0.10, false,
                             "bodyweight",
                             "Lig op de rug met de armen omhoog en de knieën boven de heupen. Laat één arm en het andere been langzaam zakken. Houd de onderrug plat tegen de grond.",
                             {
                                {Muscle::TransverseAbdominis, 0.45},
                                {Muscle::LowerAbs, 0.30},
                                {Muscle::UpperAbs, 0.15},
                                {Muscle::Obliques, 0.10}
                             }),
        ExerciseDatabase::make("Band Pull Apart", ExerciseCategory::Physio, false, 0.00, false,
                             "band",
                             "Houd een band op schouderhoogte met gestrekte armen. Trek de band uit elkaar tot hij de borst raakt en knijp de schouderbladen samen. Goed voor de houding.",
                             {
                                {Muscle::RearDeltoid, 0.45},
                                {Muscle::Rhomboids, 0.30},
                                {Muscle::MiddleTraps, 0.25}
                             }),
        ExerciseDatabase::make("External Rotation", ExerciseCategory::Physio, false, 0.00, true,
                             "band",
                             "Elleboog 90 graden tegen de zij, band in de hand. Draai de onderarm naar buiten zonder de elleboog te bewegen. Voor de rotator cuff en een gezonde schouder.",
                             {
                                {Muscle::TeresMinor, 0.60},
                                {Muscle::RearDeltoid, 0.40}
                             }),
        ExerciseDatabase::make("Wall Slide", ExerciseCategory::Physio, true, 0.05, false,
                             "wall",
                             "Sta met de rug, het hoofd en de armen tegen de muur. Schuif de armen langzaam omhoog en omlaag zonder dat ze loskomen. Voor de schouderbladen en houding.",
                             {
                                {Muscle::LowerTraps, 0.40},
                                {Muscle::SerratusAnterior, 0.35},
                                {Muscle::MiddleTraps, 0.25}
                             }),
        ExerciseDatabase::make("Scapular Push Up", ExerciseCategory::Physio, true, 0.50, false,
                             "bodyweight",
                             "Ga in plankhouding staan met gestrekte armen. Laat de borst zakken door alleen de schouderbladen naar elkaar te bewegen en duw ze dan uit elkaar.",
                             {
                                {Muscle::SerratusAnterior, 0.60},
                                {Muscle::MiddleChest, 0.20},
                                {Muscle::TransverseAbdominis, 0.20}
                             }),
        ExerciseDatabase::make("Terminal Knee Extension", ExerciseCategory::Physio, false, 0.00, false,
                             "band",
                             "Band achter de knie vastgemaakt aan een paal. Buig de knie iets en strek hem helemaal tegen de band in. Veel gebruikt na een knieblessure.",
                             {
                                {Muscle::VastusMedialis, 0.60},
                                {Muscle::VastusLateralis, 0.25},
                                {Muscle::RectusFemoris, 0.15}
                             }),
        ExerciseDatabase::make("Side Lying Leg Raise", ExerciseCategory::Physio, true, 0.15, false,
                             "bodyweight",
                             "Lig op je zij met de benen gestrekt. Hef het bovenste been tot ongeveer 45 graden met de tenen naar voren en laat langzaam zakken.",
                             {
                                {Muscle::GluteusMedius, 0.55},
                                {Muscle::TensorFasciaeLatae, 0.25},
                                {Muscle::GluteusMinimus, 0.20}
                             }),
        ExerciseDatabase::make("Eccentric Calf Raise", ExerciseCategory::Physio, true, 0.50, true,
                             "step",
                             "Sta met de voorvoet op een trede. Kom op twee benen omhoog en laat jezelf op één been in 3 seconden zakken. Bij achillespeesklachten 3 x 15.",
                             {
                                {Muscle::Gastrocnemius, 0.60},
                                {Muscle::Soleus, 0.40}
                             }),
        ExerciseDatabase::make("Chin Tuck", ExerciseCategory::Physio, true, 0.02, false,
                             "bodyweight",
                             "Zit of sta rechtop. Trek de kin recht naar achteren (een dubbele kin maken), houd 5 seconden vast. Goed bij nekklachten van veel zitten.",
                             {
                                {Muscle::NeckFlexors, 0.80},
                                {Muscle::NeckExtensors, 0.20}
                             }),
        ExerciseDatabase::make("Monster Walk", ExerciseCategory::Physio, true, 0.10, false,
                             "band",
                             "Band om de knieën of enkels, knieën licht gebogen. Zet kleine stappen zijwaarts en houd spanning op de band. Voor heupstabiliteit.",
                             {
                                {Muscle::GluteusMedius, 0.50},
                                {Muscle::GluteusMaximus, 0.20},
                                {Muscle::TensorFasciaeLatae, 0.20},
                                {Muscle::GluteusMinimus, 0.10}
                             }),
        ExerciseDatabase::make("Shoulder Blade Squeeze", ExerciseCategory::Physio, true, 0.05, false,
                             "bodyweight",
                             "Zit of sta rechtop met de armen langs je lichaam. Knijp je schouderbladen naar elkaar en naar beneden, houd 6 seconden vast en laat los. 8-12 herhalingen. Houd je nek ontspannen.",
                             {
                                {Muscle::Rhomboids, 0.45},
                                {Muscle::MiddleTraps, 0.35},
                                {Muscle::LowerTraps, 0.20}
                             }),
        ExerciseDatabase::make("Wall Climb", ExerciseCategory::Physio, true, 0.05, false,
                             "muur",
                             "Sta met je gezicht naar de muur en loop met je vingers zo hoog mogelijk omhoog, zonder je schouder op te trekken. Houd even vast en loop weer naar beneden. Goed voor beweeglijkheid van de schouder.",
                             {
                                {Muscle::FrontDeltoid, 0.35},
                                {Muscle::SerratusAnterior, 0.25},
                                {Muscle::SideDeltoid, 0.20},
                                {Muscle::LowerTraps, 0.20}
                             }),
        ExerciseDatabase::make("Prone T Raise", ExerciseCategory::Physio, true, 0.05, false,
                             "bodyweight of lichte dumbbell",
                             "Lig op je buik met de armen zijwaarts in een T-vorm. Hef de armen een stukje op door de schouderbladen samen te knijpen. Niet met je nek helpen. 2 sets van 10.",
                             {
                                {Muscle::RearDeltoid, 0.35},
                                {Muscle::MiddleTraps, 0.35},
                                {Muscle::Rhomboids, 0.30}
                             }),
        ExerciseDatabase::make("Scapular Arm Reach", ExerciseCategory::Physio, true, 0.05, false,
                             "bodyweight",
                             "Lig op je rug met de armen gestrekt naar het plafond. Reik hoger zonder de ellebogen te buigen, zodat alleen je schouderbladen bewegen, en laat langzaam terug. 8-12 herhalingen.",
                             {
                                {Muscle::SerratusAnterior, 0.60},
                                {Muscle::FrontDeltoid, 0.25},
                                {Muscle::UpperChest, 0.15}
                             }),
        ExerciseDatabase::make("Shoulder Extension Isometric", ExerciseCategory::Physio, true, 0.05, false,
                             "muur",
                             "Sta met je rug en bovenarm tegen de muur, elleboog 90 graden gebogen. Duw je elleboog 6 seconden tegen de muur zonder te bewegen en laat los. Herhalingen = herhalingen van 6 seconden.",
                             {
                                {Muscle::LowerLats, 0.40},
                                {Muscle::TeresMajor, 0.30},
                                {Muscle::RearDeltoid, 0.30}
                             }),
        ExerciseDatabase::make("Internal Rotation Band", ExerciseCategory::Physio, true, 0.05, false,
                             "weerstandsband",
                             "Elleboog 90 graden tegen je zij, de band vast aan de kant van je hand. Draai je onderarm naar je buik toe en laat langzaam terug zonder de elleboog te bewegen. 2 sets van 12.",
                             {
                                {Muscle::TeresMajor, 0.35},
                                {Muscle::UpperLats, 0.30},
                                {Muscle::UpperChest, 0.20},
                                {Muscle::FrontDeltoid, 0.15}
                             }),
        ExerciseDatabase::make("Shoulder Wand Rotation", ExerciseCategory::Physio, true, 0.05, false,
                             "bezemsteel",
                             "Lig op je rug met een stok in beide handen, ellebogen tegen je zij. Duw met de gezonde arm de andere arm zijwaarts tot je een lichte rek voelt. 15-30 seconden vasthouden.",
                             {
                                {Muscle::TeresMinor, 0.40},
                                {Muscle::RearDeltoid, 0.30},
                                {Muscle::FrontDeltoid, 0.30}
                             }),
        ExerciseDatabase::make("Neck Flexion Isometric", ExerciseCategory::Physio, true, 0.05, false,
                             "hand",
                             "Zit rechtop met je hand op je voorhoofd. Duw je hoofd tegen je hand zonder te bewegen, 6 seconden. Duw stevig maar niet maximaal. 8-12 herhalingen.",
                             {
                                {Muscle::NeckFlexors, 0.80},
                                {Muscle::UpperTraps, 0.20}
                             }),
        ExerciseDatabase::make("Neck Extension Isometric", ExerciseCategory::Physio, true, 0.05, false,
                             "hand",
                             "Zit rechtop met beide handen achter je hoofd. Duw je hoofd naar achteren tegen je handen, 6 seconden, zonder je hoofd achterover te laten kantelen. 8-12 herhalingen.",
                             {
                                {Muscle::NeckExtensors, 0.75},
                                {Muscle::UpperTraps, 0.25}
                             }),
        ExerciseDatabase::make("Neck Side Flexion Isometric", ExerciseCategory::Physio, true, 0.05, false,
                             "hand",
                             "Zit rechtop met je hand tegen de zijkant van je hoofd boven je oor. Duw je hoofd tegen je hand zonder te bewegen, 6 seconden. Doe beide kanten.",
                             {
                                {Muscle::NeckFlexors, 0.55},
                                {Muscle::NeckExtensors, 0.25},
                                {Muscle::UpperTraps, 0.20}
                             }),
        ExerciseDatabase::make("Dorsal Glide", ExerciseCategory::Physio, true, 0.05, false,
                             "bodyweight",
                             "Zit rechtop en kijk recht vooruit. Schuif je hoofd recht naar achteren (kin licht intrekken), houd 6 seconden vast en ontspan. 2-4 herhalingen. Goed bij een gespannen nek.",
                             {
                                {Muscle::NeckFlexors, 0.70},
                                {Muscle::NeckExtensors, 0.30}
                             }),
        ExerciseDatabase::make("Neck Rotation", ExerciseCategory::Physio, true, 0.05, false,
                             "bodyweight",
                             "Zit rechtop en draai je hoofd langzaam naar links tot je een lichte rek voelt. Houd 2 seconden vast en draai naar rechts. Beweeg rustig en forceer niets.",
                             {
                                {Muscle::NeckFlexors, 0.50},
                                {Muscle::NeckExtensors, 0.50}
                             }),
        ExerciseDatabase::make("Glute Bridge March", ExerciseCategory::Physio, true, 0.30, false,
                             "bodyweight",
                             "Lig in brugpositie. Houd je bekken stil en til om en om een voet op. Laat het bekken niet zakken of draaien.",
                             {
                                {Muscle::GluteusMaximus, 0.40},
                                {Muscle::TransverseAbdominis, 0.25},
                                {Muscle::BicepsFemoris, 0.20},
                                {Muscle::Obliques, 0.15}
                             }),
        ExerciseDatabase::make("Straight Leg Raise", ExerciseCategory::Physio, true, 0.10, false,
                             "bodyweight",
                             "Lig op je rug, één knie gebogen en het andere been gestrekt. Span je bovenbeen aan en hef het gestrekte been tot de hoogte van de gebogen knie. Laat langzaam zakken. Goed na knieproblemen.",
                             {
                                {Muscle::RectusFemoris, 0.50},
                                {Muscle::VastusMedialis, 0.30},
                                {Muscle::TensorFasciaeLatae, 0.20}
                             })
    };
}

// Stretches: houd elke stretch het aantal seconden vast dat je als "herhalingen" invult.
std::vector<ExerciseDefinition> RecoveryDatabase::getStretchExercises()
{
    return {
        ExerciseDatabase::make("Hamstring Stretch", ExerciseCategory::Mobility, true, 0.02, false,
                             "bodyweight",
                             "Zet de hiel op een verhoging met het been gestrekt. Buig vanuit de heup naar voren met een rechte rug tot je rek voelt. Houd 30 seconden per been.",
                             {
                                {Muscle::BicepsFemoris, 0.40},
                                {Muscle::Semitendinosus, 0.30},
                                {Muscle::Semimembranosus, 0.30}
                             }),
        ExerciseDatabase::make("Quad Stretch", ExerciseCategory::Mobility, true, 0.02, false,
                             "bodyweight",
                             "Sta op één been en trek de hiel van het andere been naar de bil. Houd de knieën naast elkaar en de heup naar voren. 30 seconden per been.",
                             {
                                {Muscle::RectusFemoris, 0.50},
                                {Muscle::VastusLateralis, 0.20},
                                {Muscle::VastusMedialis, 0.15},
                                {Muscle::VastusIntermedius, 0.15}
                             }),
        ExerciseDatabase::make("Hip Flexor Stretch", ExerciseCategory::Mobility, true, 0.02, false,
                             "bodyweight",
                             "Zet één knie op de grond in een uitvalspas. Span de billen aan en schuif de heup naar voren tot je rek voelt in de lies. 30 seconden per kant.",
                             {
                                {Muscle::RectusFemoris, 0.60},
                                {Muscle::TensorFasciaeLatae, 0.20},
                                {Muscle::AdductorLongus, 0.20}
                             }),
        ExerciseDatabase::make("Pigeon Stretch", ExerciseCategory::Mobility, true, 0.02, false,
                             "bodyweight",
                             "Leg het voorste been gebogen voor je op de grond en strek het achterste been. Zak met het bovenlichaam naar voren. 30-60 seconden per kant.",
                             {
                                {Muscle::GluteusMaximus, 0.50},
                                {Muscle::GluteusMedius, 0.30},
                                {Muscle::GluteusMinimus, 0.20}
                             }),
        ExerciseDatabase::make("Calf Stretch", ExerciseCategory::Mobility, true, 0.02, false,
                             "wall",
                             "Handen tegen de muur, één been ver naar achteren met de hiel op de grond. Buig het voorste been tot je rek in de kuit voelt. 30 seconden per been.",
                             {
                                {Muscle::Gastrocnemius, 0.65},
                                {Muscle::Soleus, 0.35}
                             }),
        ExerciseDatabase::make("Doorway Chest Stretch", ExerciseCategory::Mobility, true, 0.02, false,
                             "doorway",
                             "Zet de onderarmen tegen de deurpost op schouderhoogte. Stap rustig naar voren tot je rek in de borst voelt. Houd 30 seconden.",
                             {
                                {Muscle::MiddleChest, 0.45},
                                {Muscle::UpperChest, 0.25},
                                {Muscle::FrontDeltoid, 0.30}
                             }),
        ExerciseDatabase::make("Cross Body Shoulder Stretch", ExerciseCategory::Mobility, true, 0.02, false,
                             "bodyweight",
                             "Breng een gestrekte arm voor de borst langs en trek hem met de andere arm naar je toe. Houd de schouder laag. 30 seconden per arm.",
                             {
                                {Muscle::RearDeltoid, 0.60},
                                {Muscle::TeresMinor, 0.20},
                                {Muscle::Rhomboids, 0.20}
                             }),
        ExerciseDatabase::make("Overhead Triceps Stretch", ExerciseCategory::Mobility, true, 0.02, false,
                             "bodyweight",
                             "Breng een arm omhoog en buig hem achter het hoofd. Duw met de andere hand de elleboog zachtjes naar beneden. 30 seconden per arm.",
                             {
                                {Muscle::TricepsLongHead, 0.70},
                                {Muscle::UpperLats, 0.30}
                             }),
        ExerciseDatabase::make("Cat Cow", ExerciseCategory::Mobility, true, 0.02, false,
                             "bodyweight",
                             "Op handen en knieën: maak de rug langzaam bol (kat) en daarna hol (koe), in het ritme van je ademhaling. Elke beweging is één herhaling.",
                             {
                                {Muscle::SpinalErectors, 0.60},
                                {Muscle::UpperAbs, 0.20},
                                {Muscle::LowerAbs, 0.20}
                             }),
        ExerciseDatabase::make("Child's Pose", ExerciseCategory::Mobility, true, 0.02, false,
                             "bodyweight",
                             "Zit op de knieën en reik met de armen ver naar voren tot het voorhoofd de grond raakt. Adem rustig in de rug. Houd 30-60 seconden.",
                             {
                                {Muscle::UpperLats, 0.30},
                                {Muscle::LowerLats, 0.20},
                                {Muscle::SpinalErectors, 0.35},
                                {Muscle::GluteusMaximus, 0.15}
                             }),
        ExerciseDatabase::make("Butterfly Stretch", ExerciseCategory::Mobility, true, 0.02, false,
                             "bodyweight",
                             "Zit met de voetzolen tegen elkaar. Pak de voeten vast en laat de knieën naar de grond zakken, eventueel met lichte druk van de ellebogen. 30 seconden.",
                             {
                                {Muscle::AdductorLongus, 0.40},
                                {Muscle::AdductorBrevis, 0.30},
                                {Muscle::AdductorMagnus, 0.30}
                             }),
        ExerciseDatabase::make("Cobra Stretch", ExerciseCategory::Mobility, true, 0.02, false,
                             "bodyweight",
                             "Lig op de buik met de handen naast de borst. Duw het bovenlichaam omhoog en houd de heupen op de grond. Houd 20-30 seconden.",
                             {
                                {Muscle::UpperAbs, 0.40},
                                {Muscle::LowerAbs, 0.30},
                                {Muscle::RectusFemoris, 0.10},
                                {Muscle::SpinalErectors, 0.20}
                             }),
        ExerciseDatabase::make("Neck Side Stretch", ExerciseCategory::Mobility, true, 0.02, false,
                             "bodyweight",
                             "Zit rechtop en trek het hoofd met één hand zachtjes naar de schouder. Houd de andere schouder laag. 20-30 seconden per kant.",
                             {
                                {Muscle::UpperTraps, 0.60},
                                {Muscle::NeckExtensors, 0.20},
                                {Muscle::NeckFlexors, 0.20}
                             }),
        ExerciseDatabase::make("World's Greatest Stretch", ExerciseCategory::Mobility, true, 0.05, false,
                             "bodyweight",
                             "Maak een diepe uitvalspas, zet de hand naast de voorste voet en draai de andere arm naar het plafond. Wissel van kant. Elke draai is één herhaling.",
                             {
                                {Muscle::RectusFemoris, 0.20},
                                {Muscle::GluteusMaximus, 0.20},
                                {Muscle::BicepsFemoris, 0.15},
                                {Muscle::AdductorMagnus, 0.15},
                                {Muscle::Obliques, 0.15},
                                {Muscle::SpinalErectors, 0.15}
                             }),
        ExerciseDatabase::make("Sleeper Stretch", ExerciseCategory::Mobility, true, 0.05, false,
                             "bodyweight",
                             "Lig op je zij met je onderarm 90 graden voor je. Duw met de andere hand je onderarm zachtjes naar de grond tot je rek achter je schouder voelt. 30 seconden per kant.",
                             {
                                {Muscle::TeresMinor, 0.50},
                                {Muscle::RearDeltoid, 0.50}
                             }),
        ExerciseDatabase::make("Up The Back Shoulder Stretch", ExerciseCategory::Mobility, true, 0.05, false,
                             "handdoek",
                             "Houd een handdoek in beide handen: één hand achter je rug, de andere boven je hoofd. Trek de handdoek omhoog om de achterste hand hoger te krijgen. 30 seconden per kant.",
                             {
                                {Muscle::FrontDeltoid, 0.40},
                                {Muscle::UpperChest, 0.30},
                                {Muscle::TricepsLongHead, 0.30}
                             }),
        ExerciseDatabase::make("Neck Rotation Stretch", ExerciseCategory::Mobility, true, 0.05, false,
                             "hand",
                             "Zit rechtop en draai je hoofd naar één kant. Leg je hand zachtjes op je kin voor een lichte extra rek. 20-30 seconden per kant.",
                             {
                                {Muscle::NeckExtensors, 0.60},
                                {Muscle::UpperTraps, 0.40}
                             }),
        ExerciseDatabase::make("Levator Scapulae Stretch", ExerciseCategory::Mobility, true, 0.05, false,
                             "hand",
                             "Draai je hoofd 45 graden en kijk naar je oksel. Leg je hand op je achterhoofd en trek lichtjes naar beneden. Houd je schouder laag. 30 seconden per kant.",
                             {
                                {Muscle::UpperTraps, 0.60},
                                {Muscle::NeckExtensors, 0.40}
                             }),
        ExerciseDatabase::make("Neck Flexion Stretch", ExerciseCategory::Mobility, true, 0.05, false,
                             "bodyweight",
                             "Zit rechtop en laat je kin langzaam naar je borst zakken. Leg eventueel je handen op je achterhoofd voor een lichte rek. 20-30 seconden.",
                             {
                                {Muscle::NeckExtensors, 0.70},
                                {Muscle::UpperTraps, 0.30}
                             }),
        ExerciseDatabase::make("Overhead Lat Stretch", ExerciseCategory::Mobility, true, 0.05, false,
                             "stang of deurpost",
                             "Pak een stang of deurpost boven je hoofd en laat je heupen naar achteren zakken. Voel de rek langs je zij en je rug. 30 seconden.",
                             {
                                {Muscle::UpperLats, 0.50},
                                {Muscle::LowerLats, 0.50}
                             }),
        ExerciseDatabase::make("Biceps Wall Stretch", ExerciseCategory::Mobility, true, 0.05, false,
                             "muur",
                             "Leg je hand plat tegen de muur met je vingers naar achteren. Draai je lichaam langzaam weg tot je rek in je biceps voelt. 30 seconden per arm.",
                             {
                                {Muscle::BicepsShortHead, 0.50},
                                {Muscle::BicepsLongHead, 0.30},
                                {Muscle::FrontDeltoid, 0.20}
                             }),
        ExerciseDatabase::make("Wrist Flexor Stretch", ExerciseCategory::Mobility, true, 0.05, false,
                             "bodyweight",
                             "Strek je arm voor je met de handpalm omhoog. Trek met je andere hand je vingers zachtjes naar je toe. 20-30 seconden per arm. Goed na veel grijpen of curlen.",
                             {
                                {Muscle::ForearmFlexors, 1.00}
                             }),
        ExerciseDatabase::make("Wrist Extensor Stretch", ExerciseCategory::Mobility, true, 0.05, false,
                             "bodyweight",
                             "Strek je arm voor je met de handpalm omlaag. Duw je hand met de andere hand zachtjes omlaag. 20-30 seconden per arm.",
                             {
                                {Muscle::ForearmExtensors, 0.80},
                                {Muscle::Brachioradialis, 0.20}
                             }),
        ExerciseDatabase::make("Figure Four Stretch", ExerciseCategory::Mobility, true, 0.05, false,
                             "bodyweight",
                             "Lig op je rug en leg je enkel op de andere knie. Trek het onderste been naar je borst tot je rek in je bil voelt. 30 seconden per kant.",
                             {
                                {Muscle::GluteusMaximus, 0.50},
                                {Muscle::GluteusMedius, 0.30},
                                {Muscle::TensorFasciaeLatae, 0.20}
                             }),
        ExerciseDatabase::make("Frog Stretch", ExerciseCategory::Mobility, true, 0.05, false,
                             "bodyweight",
                             "Ga op handen en knieën en schuif je knieën zo ver mogelijk naar buiten, de voeten naar buiten gedraaid. Zak met je heupen naar achteren. 30 seconden. Doe rustig.",
                             {
                                {Muscle::AdductorMagnus, 0.40},
                                {Muscle::AdductorLongus, 0.35},
                                {Muscle::AdductorBrevis, 0.25}
                             }),
        ExerciseDatabase::make("Standing Side Bend Stretch", ExerciseCategory::Mobility, true, 0.05, false,
                             "bodyweight",
                             "Sta rechtop en strek één arm boven je hoofd. Buig je bovenlichaam naar de andere kant tot je rek langs je zij voelt. 20-30 seconden per kant.",
                             {
                                {Muscle::Obliques, 0.70},
                                {Muscle::UpperLats, 0.30}
                             }),
        ExerciseDatabase::make("Thread The Needle", ExerciseCategory::Mobility, true, 0.05, false,
                             "bodyweight",
                             "Sta op handen en knieën en schuif één arm onder je borst door naar de andere kant. Laat je schouder en oor naar de grond zakken. 30 seconden per kant.",
                             {
                                {Muscle::Rhomboids, 0.40},
                                {Muscle::MiddleTraps, 0.30},
                                {Muscle::RearDeltoid, 0.30}
                             }),
        ExerciseDatabase::make("Seated Spinal Twist", ExerciseCategory::Mobility, true, 0.05, false,
                             "bodyweight",
                             "Zit met gestrekte benen, zet één voet over het andere been en draai je bovenlichaam naar die kant. Gebruik je elleboog als steun. 30 seconden per kant.",
                             {
                                {Muscle::SpinalErectors, 0.50},
                                {Muscle::Obliques, 0.50}
                             }),
        ExerciseDatabase::make("Downward Dog", ExerciseCategory::Mobility, true, 0.05, false,
                             "bodyweight",
                             "Begin op handen en knieën en duw je heupen omhoog tot je lichaam een omgekeerde V vormt. Houd je rug lang en duw je hielen naar de grond. 30 seconden.",
                             {
                                {Muscle::BicepsFemoris, 0.25},
                                {Muscle::Gastrocnemius, 0.25},
                                {Muscle::UpperLats, 0.25},
                                {Muscle::RearDeltoid, 0.25}
                             })
    };
}
}
