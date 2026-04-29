#pragma once

class UserRepo;
class CategoryRepo;
class ProductRepo;

namespace SeedData {
    void populate(UserRepo& userRepo, CategoryRepo& catRepo, ProductRepo& productRepo);
}
