# Artifact_Data_Management_System_Demo
an artifact data management programmed by C++

# 功能：
1.	将数据保存为csv格式文件
2.	从csv格式文件中恢复所有数据
3.	合并csv表格
4.	读入新的文物数据
5.	更新已有文物数据
6.	按照类型查询
7.	按照名称查询
8.	删除
9.	判断数据是否合法
10.	用户账户控制，登录才可使用修改，否则只能查询
11.	各类别、材质的数量统计
12.	计算平均值和方差

# 字段设计：
名称  string （合法的名称不为空）
出土时间  struct date（合法的时间在1929至2026，不得早于三星堆最早被发现的时间）
出土地区  string  （合法的地区不为空）
文物年代  int（合法的时间在4800至1046年，即从三星堆文明发端直到商朝结束）
文物类别  string （合法的类别不为空）
材质 string （合法的材质不为空）
宽度 float（检测采用3θ原则）
高度 float（检测采用3θ原则）
重量 float（检测采用3θ原则）
完整程度 float（合法的完整度是百分数类型,0%~100%）

# 一个字段的结构事例：
Artifact tmp
tmp.name,tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.region,tmp.era,tmp.type,tmp.material,tmp.width,tmp.height,tmp.weight,tmp.sound

# 文件格式
*.csv 存储文物数据
*.txt 存储用户账户数据
