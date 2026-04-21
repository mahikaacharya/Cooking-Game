/**
 * @file RecipeManager
 * @brief Centralized management and lifecycle control for all the recipe challenges.
 *
 * @author Mahika Acharya
 * @version 04.16.2026
 */

#ifndef RECIPEMANAGER_H
#define RECIPEMANAGER_H

#include "Recipe.h"
#include <QList>
#include <QString>

/**
 * @brief A controller class that keeps and retrieves all available simulation levels.
 * It handles the instantiation of specific Recipe subclasses and makes sure their memory
 * is freed once exited.
 */
class RecipeManager {

public:
    /**
     * @brief Constructor that loads all recipe levels.
     */
    RecipeManager();

    /**
     * @brief Destructor that does cleanup of Recipe pointers.
     */
    ~RecipeManager();

    /**
     * @brief Searches for a recipe by its unique name.
     * @param name The name of the recipe to search for.
     * @return A pointer to the Recipe object if its found, nullptr otherwise.
     */
    Recipe* getRecipe(const QString& name) const;

    /**
     * @brief Returns the complete registry of all recipes.
     * @return A QList of Recipe pointers.
     */
    QList<Recipe*> getAllRecipes() const;

private:
    /**
     * @brief Internal registry for all the recipe levels.
     */
    QList<Recipe*> m_recipes;

    /**
     * @brief Helper to instantiate and register all recipe subclasses.
     */
    void loadRecipes();
};

#endif // RECIPEMANAGER_H
