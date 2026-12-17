#include "ProgressPredictor.h"
#include "User.h"
#include "Workout.h"
#include "StrengthExercise.h"
#include "ExerciseDefinition.h"
#include "Set.h"

#include <Eigen/Dense>
#include <QDate>
#include <algorithm>
#include <map>

namespace fq
{
// Vereiste 58: useful (non trivial) usage of an external library (not Qt)
// Eigen (third_party/eigen) lost het kleinste-kwadratenprobleem op: zoek a en b zodat de lijn
// y = a + b*x zo dicht mogelijk bij alle punten ligt. We zetten de punten in een matrix A met per
// rij [1, x] en een vector y, en Eigen lost A * [a, b] = y op met een QR-ontbinding met
// kolompivotering. Dat is numeriek stabieler dan de formule met sommen zelf uitschrijven, en
// werkt voor elk aantal punten.
LinearFit ProgressPredictor::fitLine(const std::vector<std::pair<double, double>>& points)
{
    LinearFit fit;
    if (points.empty())
    {
        return fit;
    }

    const Eigen::Index n = static_cast<Eigen::Index>(points.size());
    Eigen::MatrixXd A(n, 2);
    Eigen::VectorXd y(n);
    for (Eigen::Index i = 0; i < n; ++i)
    {
        A(i, 0) = 1.0;
        A(i, 1) = points[static_cast<std::size_t>(i)].first;
        y(i) = points[static_cast<std::size_t>(i)].second;
    }

    // Alle x gelijk: geen helling te bepalen, gebruik het gemiddelde
    if ((A.col(1).array() - A(0, 1)).abs().maxCoeff() < 1e-9)
    {
        fit.intercept = y.mean();
        return fit;
    }

    const Eigen::Vector2d solution = A.colPivHouseholderQr().solve(y);
    fit.intercept = solution(0);
    fit.slope = solution(1);
    return fit;
}

// Vereiste 43: 2 useful (modern) call-by-references
// user komt binnen als const referentie: alle workouts worden gelezen zonder kopie.
std::vector<StrengthTrend> ProgressPredictor::predict(const User& user, int weeksAhead, int minWorkouts)
{
    // Vereiste 45: useful container class
    // Per oefening (map op naam) per trainingsdag (map op datum) de beste geschatte 1RM.
    std::map<std::string, std::map<QDate, double>> best;

    for (const auto& workout : user.getWorkouts())
    {
        for (const auto& exercise : workout->getExercises())
        {
            // Vereiste 27: useful proven (dynamic) polymorphism
            // Alleen krachtoefeningen hebben sets met gewicht; cardio slaan we over (nullptr).
            const auto strength = std::dynamic_pointer_cast<StrengthExercise>(exercise);
            if (strength == nullptr || typeOf(strength->getDefinition().getCategory()) != ExerciseType::Strength)
            {
                continue;   // geen kracht, of fysio/stretch: daar is een 1RM zinloos
            }

            const ExerciseDefinition& definition = strength->getDefinition();
            const double bodyLoad = definition.isBodyweightExercise()
                                        ? user.getWeight() * definition.getBodyweightPercentage()
                                        : 0.0;

            double& dayBest = best[strength->getName()][workout->getDate()];
            for (const Set& set : strength->getSets())
            {
                dayBest = std::max(dayBest, set.getEstimated1RM(bodyLoad));
            }
        }
    }

    std::vector<StrengthTrend> trends;
    for (const auto& [name, perDay] : best)
    {
        if (static_cast<int>(perDay.size()) < minWorkouts)
        {
            continue;
        }

        // x = dagen sinds de eerste training met deze oefening, y = beste 1RM van die dag
        const QDate first = perDay.begin()->first;
        std::vector<std::pair<double, double>> points;
        for (const auto& [date, oneRepMax] : perDay)
        {
            points.emplace_back(static_cast<double>(first.daysTo(date)), oneRepMax);
        }

        const LinearFit fit = fitLine(points);
        const double lastDay = points.back().first;

        StrengthTrend trend;
        trend.exercise = name;
        trend.workouts = static_cast<int>(perDay.size());
        trend.current1RM = fit.intercept + fit.slope * lastDay;
        trend.kgPerWeek = fit.slope * 7.0;
        trend.predicted1RM = fit.intercept + fit.slope * (lastDay + 7.0 * weeksAhead);
        trends.push_back(trend);
    }

    // Snelst stijgende oefening bovenaan
    std::sort(trends.begin(), trends.end(), [](const StrengthTrend& a, const StrengthTrend& b) {
        return a.kgPerWeek > b.kgPerWeek;
    });
    return trends;
}
}
