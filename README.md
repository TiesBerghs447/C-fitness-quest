# Fitness Quest

Een Qt Widgets-applicatie (C++17) om krachttraining en cardio bij te houden. Je logt workouts, sets en
oefeningen, de app berekent calorieën, XP en welke spieren je hebt getraind, en beloont je met levels
en achievements. Eindopdracht C++.

> **Status:** accounts, workouts (kracht en cardio), presets, geschiedenis, statistieken met krachttrend,
> de 3D body map (OpenGL), vier thema's, achievements en de koppeling met het PSoC-bord werken en zijn getest met unit tests.

## Inhoud

1. [Functies](#functies)
2. [Bouwen vanaf nul (build manual)](#bouwen-vanaf-nul-build-manual)
3. [Tests draaien](#tests-draaien)
4. [Projectstructuur](#projectstructuur)
5. [UML-klassendiagram](#uml-klassendiagram)
6. [Ontwerpkeuzes](#ontwerpkeuzes)
7. [Vereisten en waar ze staan](#vereisten-en-waar-ze-staan)
8. [Git-werkwijze](#git-werkwijze)
9. [Nog te doen](#nog-te-doen)
10. [Bronvermelding](#bronvermelding)

## Functies

| Onderdeel | Status |
|---|---|
| Oefeningen: kracht (sets, reps, gewicht, RPE) en cardio (duur, afstand, hartslag) | klaar |
| Calorieën en XP per oefening (polymorfisme) | klaar |
| Volume, geschatte 1RM (Epley) per set | klaar |
| Spierbelasting per spier over meerdere workouts (`Statistics`, `MuscleProgress`) | klaar |
| Accounts met gehasht wachtwoord (SHA-256 + salt), inloggen, uitloggen en account verwijderen (met waarschuwing) | klaar |
| Opslaan en laden van gebruikers en hun workouts (sets, oefeningen, datum) in JSON (`SaveManager`) | klaar |
| Levels, XP en achievements (39 achievements: aantal workouts, level, streak in weken op rij, sets, herhalingen, totaal getild gewicht, 100 kg club, verschillende oefeningen en spiergroepen, stretchen, fysio, weekendtrainingen, The 1000 Club (squat + bench + deadlift samen 454 kg), krachtrecords op bankdrukken, squat en deadlift, lichaamsgewicht, pull-ups, push-ups en cardio-afstand en -tijd. Elk met voortgang; pagina `AchievementsWidget` met gehaald/niet gehaald, melding en PSoC-signaal bij een nieuwe) | klaar |
| Spierstatistieken op een aparte thread (`std::async`) | klaar |
| Inlog- en registreerscherm (`LoginWidget`) dat de gebruikers bewaart in `users.json`, met welkomstscherm en uitlogknop | klaar |
| Workout invoeren in de UI (`WorkoutWidget` met een blok per oefening (`ExerciseBlockWidget`): oefening toevoegen via zoeken, sets met gewicht, reps, RPE en vinkje, totaal volume, timer met de duur, XP krijgen na opslaan, 3D-lichaam dat live kleurt met de spieren van je afgevinkte sets. Een oefening haal je weg met "Verwijderen" op het blok, een niet-opgeslagen workout met "Workout verwijderen"; is er al iets afgevinkt, dan vraagt de app eerst bevestiging) | klaar |
| 156 oefeningen: 87 krachtoefeningen voor alle spiergroepen en de nek in `ExerciseDatabase`, 26 fysio-oefeningen (knie, heup, schouder, rug, nek, achillespees) en 29 stretches in `RecoveryDatabase` (bij stretches staat "herhalingen" voor seconden), en 14 cardio-oefeningen in `CardioDatabase`. Elke oefening heeft een duidelijke uitleg hoe je hem uitvoert | klaar |
| Cardio in de workout met een eigen blok (`CardioBlockWidget`): minuten, afstand, gemiddelde hartslag en bij loopbandoefeningen de helling (%). Met afstand en helling rekent de app de calorieën met de ACSM-formule (snelheid en helling), en per procent helling krijg je 10 % meer XP. Wordt opgeslagen als `CardioExercise` en getoond in de geschiedenis | klaar |
| Oefeningen zoeken op naam, soort (Kracht, standaard; Fysio, Stretchen, Cardio of alles) en spiergroep, met de uitleg van de geselecteerde oefening en een klein 3D-lichaam dat de spieren van die oefening laat oplichten. Met vinkjes kies je meerdere oefeningen in één keer; ze blijven aangevinkt als je verder zoekt of filtert (`ExerciseSearchDialog`) | klaar |
| Hardware: PSoC 6-bord (CY8CKIT-062-WiFi-BT) met TFT-shield (CY8CKIT-028-TFT, liggend 320 x 240) krijgt commando's via UART (`SerialConnection`). Het scherm volgt de app: "Inloggen" met een draaiend laadsymbool, "Welkom, naam" met level, tijdens een workout duur, totaal volume en de rusttimer met balk, op de achievementspagina de bijna-gehaalde achievements met voortgang, en op de statistiekenpagina een radar met zes assen (rug, borst, core, schouders, armen, benen) voor de gekozen periode tegenover de periode ervoor. Klik je op de body map een spier aan, dan toont het bord 8 seconden de naam, het percentage met een gekleurde balk en het aantal sets. Draait de app niet (geen hartslag `PING` in 5 seconden, of `BYE` bij afsluiten), dan toont het bord "Niet gestart". Wordt het bord pas later aangesloten, dan verbindt de app vanzelf. De LED knippert tijdens de rust en bij een level-up of achievement (`fitnessQuestPSoC/`) | klaar |
| Dashboard met zijbalk (Dashboard, Workout, Geschiedenis, Statistieken, Achievements; de knop van de open pagina licht op), level, XP-balk en laatste workouts (`DashboardWidget`) | klaar |
| Vier thema's, te kiezen onderaan de zijbalk en bewaard per gebruiker in `users.json`: Donker blauw, Donker sport (zwart met oranje), Licht (wit met groen) en Glas (glasmorfisme: halfdoorzichtige kaarten met een lichte rand op een paars-blauw verloop). Elk thema is één Qt-stylesheet voor de hele app met ronde knoppen en kaarten, en geeft de body map een passende achtergrond (`Theme`) | klaar |
| Geschiedenis: zelf een periode kiezen (van/tot met kalender), de workouts uit die periode (nieuwste eerst) met per workout de oefeningen, elke set, volume, XP en kcal, en een 3D-lichaam met de spieren van de hele periode of van de gekozen workout (`HistoryWidget`) | klaar |
| Statistieken: totalen en belasting per spiergroep voor 7 dagen, 30 dagen of alles, met een balk en de datum van de laatste training. Rekent op een aparte thread (`StatisticsWidget`, `Statistics`) | klaar |
| Krachttrend per oefening op de statistiekenpagina: geschatte 1RM nu, stijging per week en voorspelling over 4 weken, met lineaire regressie (kleinste kwadraten) via de externe library Eigen (`ProgressPredictor`) | klaar |
| Presets: de oefeningen op het workoutscherm opslaan als sjabloon (bv. "Push") en later met "Preset laden" als blokken neerzetten (met evenveel lege sets als toen), overschrijven of verwijderen. Bij "Start workout" op een leeg scherm kies je meteen een preset of een lege workout. Bewaard per gebruiker in `users.json` (`WorkoutPreset`) | klaar |
| 3D body map op de workout-, geschiedenis- en statistiekenpagina (OpenGL): een anatomisch lichaam (spieren en skelet) waarin elke losse spier uit de database (47 spieren, bv. voorste deltaspier, lange kop van de triceps, vastus lateralis) apart kleurt van blauw (niet getraind) via geel naar rood (meest getraind) in de gekozen periode. Slepen om te draaien, scrollen om te zoomen, knoppen Voor, Achter en Heel lichaam. Klik op een spier: de camera zoomt er vloeiend op in, de rest wordt donker, en eronder staat hoeveel je hem trainde, een advies (meer sets, of rust) de sets per week tegenover de richtlijn van 10 tot 20, wanneer je hem het laatst trainde, en de 4 krachtoefeningen die hem het meest gebruiken plus een stretch. Met + zet je zo'n oefening meteen als blok in je workout (`BodyMapPanel`, `MuscleAdvice`). Verder: knop Herstel (rood = vandaag getraind, groen = na 3 dagen hersteld), een waarschuwing als spieren scheef getraind zijn (borst/rug, voorste/achterste delta, quadriceps/hamstrings, biceps/triceps), op de statistiekenpagina de vorige periode als tweede lichaam met dezelfde kleurschaal, en Opslaan als PNG. Belichting (Blinn-Phong, tegenlicht en randlicht) in eigen shaders, een achtergrond met verloop en lichtvlek en een zachte schaduw onder de voeten (`scene.vert`/`scene.frag`, getekend zonder hoekpunten via `gl_VertexID`), een legenda met kleurbalk, bij een gekozen spier een pulserende gloed met de rest als hologram (screen-door transparency met een Bayer-patroon in de shader), anti-aliasing, model uit een OBJ-bestand met één object per `Muscle`-waarde, plus `Bone` en `Other` (`BodyMapWidget`, `ObjLoader`). Bron van het model: zie Bronvermelding | klaar |
| Aanbevelingen voor de volgende training | gepland |

## Bouwen vanaf nul (build manual)

Het project is te bouwen op een schone pc met alleen Qt.

### Wat je nodig hebt

- **Qt 6.11.3** met de kit **llvm-mingw 64-bit** (Windows) en de module **Qt Serial Port**, geïnstalleerd via de
  Qt Online Installer. Kies bij het installeren: *Qt 6.11.3 → llvm-mingw 64-bit* en onder *Additional Libraries*
  *Qt Serial Port*, en onder *Developer and Designer Tools* de *llvm-mingw*-compiler en *Qt Creator*.
  De app gebruikt `QT += widgets serialport openglwidgets`. OpenGL Widgets zit standaard bij Qt, daarvoor hoef je niets extra te kiezen. Zonder bord aangesloten werkt de app gewoon.
- **ModusToolbox** (alleen om de firmware in `fitnessQuestPSoC/` op het PSoC-bord te zetten). Open het project, kies
  *Library Manager → Update* (of `make getlibs`) zodat `emwin`, `CY8CKIT-028-TFT` en `retarget-io` worden opgehaald, en programmeer het bord.
- **Eigen 3.4.0** (externe C++-library voor lineaire algebra) zit al in `fitnessQuest/third_party/eigen/`. Het is alleen headers,
  dus je hoeft niets te installeren of te bouwen: `fitnessQuest.pro` zet die map in de `INCLUDEPATH`.
- **Git** om het project te downloaden.
- Een compiler met C++17-ondersteuning (zit bij de MinGW-kit).

### Stappen

1. Download het project:
   ```bash
   git clone https://github.com/TiesBerghs447/C-fitness-quest.git
   cd C-fitness-quest
   ```
2. Open **Qt Creator** en kies *File → Open File or Project…*.
3. Open `fitnessQuest/fitnessQuest.pro` (alleen de app) of `fitnessQuest/fitnessQuestAll.pro` (de app **en** alle tests).
4. Kies bij *Configure Project* de kit **Desktop Qt 6.11.3 llvm-mingw 64-bit** en klik *Configure Project*. Andere kits missen soms Qt Serial Port.
5. Bouw met **Ctrl+B** (of de hamer linksonder).
6. Start de app met **Ctrl+R** (de groene pijl).

### Bouwen zonder Qt Creator (command line)

Vanuit een terminal waarin de Qt-omgeving staat (bijvoorbeeld *Qt 6.11.3 (llvm-mingw 64-bit)* uit het startmenu):

```bash
cd fitnessQuest
mkdir build && cd build
qmake ../fitnessQuest.pro
mingw32-make
./debug/FitnessQuest.exe
```

### Veelvoorkomende problemen

- **Menu is grijs / "no kit"**: ga naar *Projects* en selecteer een kit, klik *Configure Project*.
- **`'xxx.moc' file not found`**: dit verdwijnt na het bouwen. Het bestand wordt dan gegenereerd.
- **Rare linkfouten na het toevoegen van een bestand**: *Build → Run qmake* en daarna *Rebuild All*.

## Tests draaien

Elke test is een eigen project in `tests/` (Qt Test). Draai ze via `fitnessQuestAll.pro` of open één
`.pro` en druk op **Ctrl+R**; de uitkomst staat onder *Test Results* / *Application Output*.

| Test | Wat wordt getest |
|---|---|
| `tst_set` | volume, volume met lichaamsgewicht, Epley 1RM, uitzondering bij negatief gewicht, RPE-begrenzing en `==` |
| `tst_muscleprogress` | optellen van belasting en laatst-getraind-datum |
| `tst_statistics` | spierbelasting over workouts en oefeningen, dat de thread-versie hetzelfde uitrekent, dat elke spier bij de juiste spiergroep hoort, dat elke spiergroep een radaras heeft, dat een helling meer calorieën en XP geeft, dat de beste oefeningen voor een spier op volgorde staan, dat elke spier minstens één krachtoefening heeft, gewogen sets per spier, de balans-waarschuwing en de uitleg met links om een oefening toe te voegen |
| `tst_user` | wachtwoord hashen en controleren, account terugladen, preset met dezelfde naam overschrijven en verwijderen, streak telt weken op rij met minstens één workout (issue #1) |
| `tst_usermanager` | registreren, inloggen, uitloggen, de signalen daarbij en account verwijderen |
| `tst_savemanager` | opslaan en laden (de streak wordt weer uit de workouts berekend), ontbrekend bestand, kapot bestand (uitzondering), een beschadigd bestand wordt bewaard als back-up (issue #3), workouts terugladen (roundtrip), cardio terugladen met duur, afstand, hartslag en helling, presets terugladen in dezelfde volgorde met het aantal sets, en het gekozen thema per gebruiker |
| `tst_achievements` | wanneer een achievement wordt ontgrendeld, dat `getAll` ook de niet gehaalde met de juiste status geeft, dat een set van 100 kg "100 kg club" ontgrendelt en dat The 1000 Club pas bij 454 kg opengaat |
| `tst_objloader` | OBJ-lader van de body map: vierkant wordt 2 driehoeken, objecten met dezelfde naam samenvoegen, normaal zelf berekenen, foute index en ontbrekend bestand geven een exception, het meegeleverde model heeft een object voor elk van de 47 spieren en het skelet |
| `tst_theme` | elke themanaam in `users.json` geeft hetzelfde thema terug, een onbekende of lege naam geeft het standaardthema, geen stylesheet heeft nog een `@kleur` over, en `apply` zet het thema en de body map-kleuren |
| `tst_progresspredictor` | lineaire regressie met Eigen (exacte lijn, kleinste kwadraten, alle punten op één dag) en de 1RM-voorspelling per oefening |

## Projectstructuur

```
C-fitness-quest/              root van de repository (README.md, .gitignore)
└── fitnessQuest/             het project
    ├── fitnessQuest.pro      app
    ├── fitnessQuestAll.pro   app + alle tests
    ├── main.cpp              start alleen de QApplication en het hoofdvenster
    ├── src/
    │   ├── models/           gegevens: Set, Workout, User, ExerciseDefinition, Statistics, Utils (template), ProgressPredictor, WorkoutPreset, ObjLoader, MuscleAdvice, ExerciseDatabase, RecoveryDatabase, CardioDatabase, ...
    │   ├── exercises/        Exercise (abstract), StrengthExercise, CardioExercise
    │   ├── managers/         UserManager, SaveManager, SerialConnection (UART naar het PSoC-bord)
    │   ├── achievements/     Achievements
    │   └── ui/               MainWindow, LoginWidget, DashboardWidget, AchievementsWidget, HistoryWidget, StatisticsWidget, BodyMapWidget (OpenGL), BodyMapPanel (lichaam met uitleg), Theme (stylesheets), WorkoutWidget, ExerciseBlockWidget, CardioBlockWidget, ExerciseSearchDialog
    ├── resources/            resources.qrc met de shaders (body.vert/.frag voor het lichaam, scene.vert/.frag voor achtergrond en schaduw) en het 3D-model (models/body.obj)
    ├── tests/                één Qt Test-project per onderdeel
    └── third_party/eigen/    Eigen 3.4.0 (alleen headers, MPL2-licentie), gebruikt door ProgressPredictor

fitnessQuestPSoC/             firmware voor het PSoC 6-bord (ModusToolbox, C, emWin): leest UART-regels, tekent het TFT-scherm en stuurt de LED aan
```

Alles zit in de namespace `fq`.

## UML-klassendiagram

```mermaid
classDiagram
    class Exercise {
        <<abstract>>
        -shared_ptr~const ExerciseDefinition~ definition
        -int durationMinutes
        +getName() string
        +getDurationMinutes() int
        +getDefinition() ExerciseDefinition&
        +calculateCalories(double)* double
        +calculateXP(double)* int
    }
    class StrengthExercise {
        -vector~Set~ sets
        +addSet(Set)
        +getTotalVolume(double) double
        +calculateCalories(double) double
        +calculateXP(double) int
    }
    class CardioExercise {
        -double distanceKm
        -uint8_t avgHeartRate
        +calculateCalories(double) double
        +calculateXP(double) int
    }
    class Set {
        -double weightKg
        -uint8_t reps
        -uint8_t rpe
        +Set(Set)
        +operator==(Set, Set)$ bool
        +getVolume(double) double
        +getEstimated1RM(double) double
    }
    class ExerciseDefinition {
        -string name
        -ExerciseCategory category
        -map~Muscle,double~ muscleActivation
        -double metValue
    }
    class Workout {
        -vector~shared_ptr~Exercise~~ exercises
        -QDate date
        +getTotalCalories(double) double
        +getTotalXP(double) int
    }
    class User {
        -string username
        -string passwordHash
        -string salt
        -int level
        -int xp
        -int streak
        +checkPassword(string) bool
        +addXP(int)
        +addWorkout(shared_ptr~Workout~)
    }
    class UserManager {
        -vector~unique_ptr~User~~ users
        -User* currentUser
        +registerUser() bool
        +login() bool
        +logout()
        +saveToFile(QString) bool
        +loadFromFile(QString) bool
        +removeCurrentUser() bool
    }
    class SaveManager {
        +saveUsers(users, path)$ bool
        +loadUsers(users, path)$ bool
    }
    class Statistics {
        +calculateMuscleProgress(workouts, bodyWeight) map
        +calculateMuscleProgressAsync(workouts, bodyWeight) future
    }
    class MuscleProgress {
        -Muscle muscle
        -double totalLoad
        -int setCount
        -QDate lastTrained
        +MuscleProgress(MuscleProgress)
        +addLoad(double, QDate)
    }
    class Utils {
        <<template>>
        +clampValue(T, T, T)$ T
    }
    class Achievements {
        +getUnlocked(User)$ vector~string~
    }
    class MainWindow

    Exercise <|-- StrengthExercise : erft
    Exercise <|-- CardioExercise : erft
    StrengthExercise *-- Set : compositie
    Exercise o-- ExerciseDefinition : aggregatie
    Workout o-- Exercise : aggregatie
    User o-- Workout : aggregatie
    UserManager *-- User : bezit
    UserManager ..> SaveManager : gebruikt
    Statistics ..> Workout : leest
    Statistics ..> MuscleProgress : maakt
    Achievements ..> User : leest
    Set ..> Utils : gebruikt
    MainWindow ..> UserManager : gebruikt
    class BodyMapWidget {
        <<QOpenGLWidget>>
        -vector~Part~ parts
        -QOpenGLShaderProgram program
        -map~Muscle,double~ muscleLoads
        +setMuscleLoads(map)
        +showWorkouts(vector~Workout~, double)
        +focusMuscle(Muscle)
        +clearFocus()
        +showFront()
        +showBack()
        #initializeGL()
        #paintGL()
    }
    class ObjLoader {
        +load(QString)$ map~string,Mesh~
        +parse(QString)$ map~string,Mesh~
    }
    class Mesh {
        +vector~float~ vertices
        +vertexCount() int
    }
    class BodyMapPanel {
        <<QWidget>>
        +map() BodyMapWidget*
        +setTitle(QString)
        +setShowBalance(bool)
        addExerciseRequested(QString) signal
        muscleShown(QString, int, double) signal
    }
    class Theme {
        +names()$ QStringList
        +key(Id)$ QString
        +fromKey(QString)$ Id
        +apply(Id)$
        +styleSheet(Id)$ QString
        +bodyMapColors()$ BodyMapColors
        -currentId()$ Id&
    }
    MainWindow ..> Theme : kiest thema
    BodyMapWidget ..> Theme : achtergrond
    class MuscleAdvice {
        +weightedSets(vector~Workout~)$ map~Muscle,double~
        +balanceWarnings(map)$ QStringList
        +html(Muscle, MuscleInfo, double, QDate)$ QString
    }
    BodyMapPanel ..> MuscleAdvice : uitleg en balans
    BodyMapPanel *-- BodyMapWidget : bevat
    StatisticsWidget *-- BodyMapPanel : toont
    WorkoutWidget *-- BodyMapPanel : toont
    HistoryWidget *-- BodyMapPanel : toont
    BodyMapPanel ..> ExerciseDatabase : beste oefeningen
    BodyMapWidget ..> ObjLoader : laadt model
    ObjLoader ..> Mesh : maakt
```

## Ontwerpkeuzes

- **Abstracte basisklasse `Exercise`.** `Workout` werkt alleen met `Exercise` en roept `calculateCalories` en
  `calculateXP` aan. Kracht rekent op volume, cardio op afstand of duur. Een nieuwe soort oefening vraagt
  geen aanpassing in `Workout` (dynamisch polymorfisme).
- **Oefeningen delen een `ExerciseDefinition`** (naam, spieren, MET-waarde) via `shared_ptr<const ...>`. De
  gegevens staan op één plek en een oefening kan ze nooit wijzigen.
- **Compositie en aggregatie.** `StrengthExercise` bezit zijn `Set`s by value (compositie). `Workout` deelt zijn
  oefeningen met `shared_ptr` (aggregatie).
- **Encapsulation.** Velden zijn `private`. Kindklassen gebruiken getters van de basisklasse.
- **Wachtwoorden worden nooit bewaard.** Alleen een SHA-256-hash met een willekeurige salt per gebruiker.
- **`UserManager` is een `QObject`** met signalen (`userLoggedIn`, `userLoggedOut`) zodat de UI kan reageren
  zonder dat `UserManager` de UI kent.
- **Opslag in JSON** via `QJsonDocument` en `QFile`. Een ontbrekend bestand is normaal (eerste start), een kapot
  bestand geeft een `std::runtime_error`.

## Vereisten en waar ze staan

In de code staat bij elke vereiste een comment `// Vereiste X: <tekst van de opdracht>` met uitleg.
Zoek in de code met Ctrl+F op `Vereiste X`.

| Vereiste | Plek (voorbeeld) |
|---|---|
| 1 Klassendiagram | [UML-klassendiagram](#uml-klassendiagram) in deze README |
| 2 Abstractie | `Exercise.h` |
| 3 Encapsulation | `Exercise.h`, `Set.cpp`, `User.h`, `StrengthExercise.h` |
| 4 Inheritance | `CardioExercise.h`, `StrengthExercise.h` |
| 5 Polymorfisme | `Workout.cpp`, `CardioExercise.cpp`, `StrengthExercise.cpp`, `WorkoutWidget.cpp` (cardioblok wordt `CardioExercise`) |
| 6 Compositie | `StrengthExercise.h` (`vector<Set>`) |
| 7, 8, 9 Basisklasse, abstract, virtual | `Exercise.h` |
| 10 Geen OOP-fouten | zie hele project; virtuele destructor, geen publieke velden |
| 11 Schone main | `main.cpp` maakt alleen `QApplication` en `MainWindow` aan en start de event loop; alle logica zit in klassen |
| 12 Geen globals, wel statics | `User.h` (`hashPassword`), `StrengthExercise.h` (`MET`), `SaveManager.h`, `SaveManager.cpp` (hulpfuncties in naamloze namespace), `Theme.cpp` (`currentId()`: het gekozen thema als static in een functie in plaats van een globale variabele) |
| 13 Include guards | alle headers |
| 14 Uniforme codestijl | camelCase voor functies en variabelen, PascalCase voor klassen, één klasse per header/cpp-paar, commentaar boven functies en bij elke vereiste |
| 15 Aparte headers | elke klasse heeft een eigen `.h` en `.cpp` in `src/` (header-only: `WorkoutPreset.h`, `MuscleGroup.h`, `ExerciseCategory.h`) |
| 16, 17 Compileert, crasht niet, volledig werkend | `fitnessQuestAll.pro` bouwt de app en alle tests; alle unit tests slagen, zie [Tests draaien](#tests-draaien) |
| 18 Genoeg git-commits | zie de commitgeschiedenis op GitHub (sinds november, ongeveer wekelijks of vaker) |
| 19 Juiste bestanden op git | alleen broncode, tests, README en de gevendorde Eigen-headers; `build/`, `*.user`, `.qtcreator/` staan in `.gitignore` |
| 20 Build manual | [Bouwen vanaf nul](#bouwen-vanaf-nul-build-manual) in deze README |
| 21, 22 Default- en parameterconstructors | `Set.cpp`, `User.cpp`, `CardioExercise.cpp` |
| 23 Kopieerconstructors | `Set.cpp`, `MuscleProgress.cpp` |
| 24 Destructors | `Exercise.cpp`, `mainwindow.cpp` |
| 25 Member initialization | `Set.cpp`, `User.cpp`, `CardioExercise.cpp`, `WorkoutPreset.h` |
| 26 Constructor forwarding | `CardioExercise.cpp` |
| 27 Dynamisch polymorfisme | `Workout.cpp`, `Statistics.cpp`, `SaveManager.cpp` (`dynamic_cast` naar `StrengthExercise` of `CardioExercise`), `HistoryWidget.cpp`, `Achievements.cpp` (`dynamic_pointer_cast` om sets te tellen) |
| 28 `this` | `Set.cpp`, `User.h` |
| 29, 31, 32 Memberfunctie, -variabele, getters/setters | `Set`, `MuscleProgress`, `User` |
| 30 Default values | `Set.h`, `MuscleProgress.h`, `CardioExercise.h`, `ExerciseBlockWidget.h` (`startSets = 1`) |
| 33 Inline | `Set.h`, `ExerciseCategory.h` (`typeOf`), `MuscleGroup.h` (`groupOf`), `User.h` (`getTheme`, `setTheme`) |
| 34 Template | `Utils.h` (`clampValue`, gebruikt in `Set.cpp`) |
| 35 Friend | `Set.h` (`operator==`), `ExerciseDatabase.h` (`friend class RecoveryDatabase` en `CardioDatabase` voor de hulpfunctie `make()`) |
| 36 Namespaces | alles in `fq` |
| 37 Zuinige types | `Set.h`, `CardioExercise.h` (`uint8_t`) |
| 38, 39 Const referenties | `Statistics.cpp`, `Workout.h`, `User.h`, `SaveManager.cpp`, `ExerciseSearchDialog.cpp` |
| 40 Smart pointers | `shared_ptr` in `Workout.h`/`Exercise.h`, `unique_ptr` in `UserManager.h` |
| 41, 42 new en delete | `mainwindow.cpp`, `UserManager.cpp`, `LoginWidget.cpp` (kinderen worden door Qt opgeruimd) |
| 43 Call-by-reference | `SaveManager.cpp`, `Achievements.cpp`, `LoginWidget.h` (`UserManager&`) |
| 44 String class | `User.h` |
| 45 Container | `StrengthExercise.h`, `Statistics.cpp`, `Achievements.cpp`, `WorkoutWidget.h` (`vector<ExerciseDefinition>`) |
| 46 `nullptr` | `UserManager.cpp`, `mainwindow.cpp` (`onWorkoutSaved`), `Achievements.cpp` |
| 47 File-I/O | `SaveManager.cpp`, `mainwindow.cpp` (laden bij starten), `ObjLoader.cpp` (3D-model lezen), `BodyMapPanel.cpp` (body map opslaan als PNG) |
| 48 Exceptions | `Set.cpp`, `SaveManager.cpp`, `mainwindow.cpp` (opvangen), `ObjLoader.cpp` en `BodyMapWidget.cpp` (kapot of ontbrekend model) |
| 49 Lambda | `Achievements.cpp`, `User.cpp` (`find_if` en `remove_if` voor presets), `StatisticsWidget.cpp` |
| 51 Eigen Qt-klasse | `UserManager.h`, `LoginWidget.h`, `WorkoutWidget.h`, `ExerciseSearchDialog.h`, `DashboardWidget.h`, `ExerciseBlockWidget.h`, `AchievementsWidget.h`, `HistoryWidget.h`, `StatisticsWidget.h`, `CardioBlockWidget.h`, `BodyMapWidget.h`, `BodyMapPanel.h` |
| 50 Threads | `Statistics.cpp` (`calculateMuscleProgressAsync`), gebruikt in `StatisticsWidget.cpp` |
| 52 Signals/slots | `UserManager.cpp`, `LoginWidget.cpp`, `WorkoutWidget.cpp` (`workoutSaved`), `ExerciseSearchDialog.cpp` (zoeken en filteren), `BodyMapPanel.cpp` (spier aanklikken geeft uitleg, + voegt een oefening toe), `mainwindow.cpp` |
| 59 Hardware | `mainwindow.cpp` (`updateBoardScreen` stuurt `SCREEN LOGIN`, `WELCOME`, `SCREEN WORKOUT`, `ACHITEM`, `SCREEN ACHIEVEMENTS`, `RADAR` en `SCREEN STATS`; verder `MUSCLE` bij een aangeklikte spier, `REST n`, `REST_DONE`, `LEVELUP`, `ACHIEVEMENT`, elke seconde `STATS` en elke 2 seconden `PING`), `SerialConnection.cpp` (UART, 115200 baud, zoekt het KitProg-bord, stuurt `BYE` bij afsluiten), `fitnessQuestPSoC/fitnessQuest/main.c` (leest de commando's, tekent zeven schermen op de TFT (ook "Niet gestart" en de radar met `GUI_FillPolygon`) zonder flikkeren en laat de LED knipperen) |
| 56 Zinvolle GUI | `LoginWidget.cpp` (inloggen en account maken), `WorkoutWidget.cpp` en `ExerciseBlockWidget.cpp` (workout invoeren met blokken per oefening), `ExerciseSearchDialog.cpp` (zoeken op naam en categorie, met uitleg per oefening), `mainwindow.cpp` (zijbalk met pagina's en uitlogknop), `DashboardWidget.cpp` (level, XP-balk, statistieken, laatste workouts), `AchievementsWidget.cpp` (alle achievements met status), `HistoryWidget.cpp` (workoutgeschiedenis met eigen periode, details en body map), `StatisticsWidget.cpp` (belasting per spiergroep per periode) |
| 53 Unit tests | `tests/` |
| 54 Bug ticket opgelost | issue #1 (streak bleef 0), opgelost op branch `issue-1-streak` in `User.cpp` (`addWorkout`) en `SaveManager.cpp`, commit met `Fixes #1`. Ook issue #3 (beschadigd users.json werd overschreven), opgelost op branch `issue-3-damaged-file` in `SaveManager.cpp` (`backupDamagedFile`) en `mainwindow.cpp`, commit met `Fixes #3` |
| 55 Bug ticket gemeld bij een ander project | [QuintenG99/MidicontrollerSimulator#3](https://github.com/QuintenG99/MidicontrollerSimulator/issues/3): het project bouwt niet op Linux en macOS, omdat `#include "sim_buttonstate.h"` en `#include "command.h"` andere hoofdletters gebruiken dan de bestanden `Sim_ButtonState.h` en `Command.h` |
| 57 OpenGL | `BodyMapWidget.h/.cpp` (`QOpenGLWidget` met VAO/VBO per spier (47), eigen camera, color picking met een framebuffer), `resources/shaders/body.vert` en `body.frag` (Blinn-Phong-belichting), `ObjLoader.cpp` (3D-model), `main.cpp` (OpenGL 3.3 Core + 4x anti-aliasing) |
| 58 Externe library | `ProgressPredictor.cpp` (Eigen: QR-ontbinding voor de kleinste-kwadratenlijn door je 1RM per dag), `third_party/eigen/` |
| 60 Nice extra | 1. **TFT-dashboard op de PSoC**: zeven schermen liggend (320 x 240) zonder flikkeren, spinnenweb-radar van de spiergroepen (deze periode tegenover de vorige) en "Niet gestart" na 5 s zonder `PING` (`fitnessQuestPSoC/fitnessQuest/main.c` `drawStatsScreen`, `mainwindow.cpp` `updateBoardScreen`). 2. **Gamification**: XP, levels en 25 achievements met voortgang, melding en signaal naar het bord (`Achievements.cpp`). 3. **Oefeningendatabase en sportwetenschap**: 156 oefeningen met stapsgewijze uitleg (kracht, fysio, stretches, cardio) en calorieën met MET-waarden en de ACSM-formule met helling (`ExerciseDatabase.cpp`, `CardioExercise.cpp`) |

## Git-werkwijze

- Kleine, regelmatige commits (ongeveer wekelijks of vaker), met een duidelijke boodschap.
- Alleen broncode, `.pro`-bestanden, tests en documentatie staan in git.
  `build/`, `*.user`, `.qtcreator/`, `*.autosave` en bij de firmware `mtb_shared/` en `.metadata/` staan in `.gitignore`.

## Nog te doen

- Aanbevelingen voor de volgende training (`RecommendationEngine`).

## Bronvermelding

Het 3D-model `resources/models/body.obj` is afgeleid van [Ecorche](https://github.com/Charleeh/ecorche) (CC BY-SA 4.0),
dat zelf gebaseerd is op [BodyParts3D](https://lifesciencedb.jp/bp3d/) (© DBCLS, CC BY 4.0) en
[Z-Anatomy](https://www.z-anatomy.com/) (CC BY-SA 4.0). Voor deze app is het model vereenvoudigd (ongeveer 130 000 driehoeken)
en zijn de spieren per `Muscle`-waarde gegroepeerd. Het afgeleide model valt onder dezelfde licentie, CC BY-SA 4.0.
