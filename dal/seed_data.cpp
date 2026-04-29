#include "seed_data.h"
#include "dal/user_repo.h"
#include "dal/category_repo.h"
#include "dal/product_repo.h"
#include "domain/user.h"
#include "domain/category.h"
#include "domain/product.h"

namespace SeedData {

void populate(UserRepo& userRepo, CategoryRepo& catRepo, ProductRepo& productRepo)
{
    if (!catRepo.getAll().empty()) return;

    // 管理员
    User admin(0, "admin", "123", 1);
    userRepo.insert(admin);

    // 测试客户
    User customer(0, "test", "123", 0, "北京市海淀区", "13800001111");
    userRepo.insert(customer);

    // 分类
    Category cat1(0, "电子产品", "手机、电脑及配件");
    Category cat2(0, "办公用品", "文具及办公设备");
    Category cat3(0, "生活用品", "日常消费品");
    catRepo.insert(cat1);
    catRepo.insert(cat2);
    catRepo.insert(cat3);

    // 商品
    Product p1(0, "机械键盘", 299.00, 50, "Cherry青轴 RGB背光", cat1.categoryId());
    Product p2(0, "无线鼠标", 99.00, 200, "2.4G无线 静音按键", cat1.categoryId());
    Product p3(0, "USB-C 数据线", 29.90, 500, "1米 快充", cat1.categoryId());
    Product p4(0, "A4打印纸", 25.00, 1000, "500张×5包", cat2.categoryId());
    Product p5(0, "中性笔", 2.50, 2000, "0.5mm 黑色 12支装", cat2.categoryId());
    Product p6(0, "文件夹", 8.00, 300, "A4 双夹", cat2.categoryId());
    Product p7(0, "保温杯", 89.00, 150, "500ml 不锈钢", cat3.categoryId());
    Product p8(0, "纸巾", 15.90, 800, "3层 120抽×10包", cat3.categoryId());

    productRepo.insert(p1); productRepo.insert(p2);
    productRepo.insert(p3); productRepo.insert(p4);
    productRepo.insert(p5); productRepo.insert(p6);
    productRepo.insert(p7); productRepo.insert(p8);
}

} // namespace SeedData
