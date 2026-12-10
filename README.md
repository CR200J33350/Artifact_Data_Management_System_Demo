# Artifact_Data_Management_System_Demo
an artifact data management programmed by C++
功能：
1.	将数据保存为csv格式文件
2.	从csv格式文件中：
恢复所有数据
合并
3.	读入新的文物数据
4.	更新已有文物数据
5.	按照类型查询
6.	按照名称查询
7.	删除
8.	判断数据是否合法
9.	用户账户控制，登录才可使用修改，否则只能查询
10.	各类别、材质的数量统计
11.	计算平均值和方差

字段设计：
名称  string （合法的名称不为空）
出土时间  struct date（合法的时间在1929~2026，不得早于三星堆最早被发现的时间）
出土地区  string  （合法的地区不为空）
文物年代  int（合法的时间在4800~1046年，即从三星堆文明发端直到商朝结束）
文物类别  string （合法的类别不为空）
材质 string （合法的材质不为空）
宽度 float（检测采用3θ原则）
高度 float（检测采用3θ原则）
重量 float（检测采用3θ原则）
完整程度 float（合法的完整度是百分数类型,0%~100%）

例如一个结构体字段：
Artifact tmp
tmp.name,tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.region,tmp.era,tmp.type,tmp.material,tmp.width,tmp.height,tmp.weight,tmp.sound

文件格式：
*.csv 存储文物数据
*.txt 存储用户账户数据
