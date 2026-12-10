#include<stdio.h>
#include<string.h>
#include<iostream> 
#include<unordered_set> 
#include<vector> // 便于添加和便于读取长度的数组 
#include<stdbool.h> 
#include<cmath> // 开平方

#define MAXSIZE 32767 // 定义条目数目上限
#define SOURCE_FILE "data.csv" //  定义数据源文件名
#define ABNORMAL_VALUE_FILE "abnormal.csv"
#define WASHED_FILE "washed_data.csv"

using namespace std;

// 用户账户控制相关变量
bool logged = false;
char account[101];

// 文物出土时间标记
struct date{
	int year;
	int month;
	int day;
};


// 文物信息结构体
struct artifact{
	char name[101];
	date unearth; // 名称
	char region[101]; // 出土时间
	int era; // 年代
	char type[101]; // 类别
	char material[101]; // 材质
	float width; // 宽度
	float height; // 高度
	float weight; // 重量
	float sound;  // 完整程度
};

// 判断a 是否在闭区间 [floor,ceilling] 之中
bool in_range(int a,int floor,int ceilling){
	if(a >= floor && a <= ceilling) return true;
	else return false;
}
// 3θ原则检验
bool mean_eval(int vary,int mean,int target){
	if(in_range(target,mean-3*sqrt(vary),mean+3*sqrt(vary))) return true;
	else return false;
}

// 构建数组容器存放文物数据
artifact datas[MAXSIZE];
int count=0;

// 打印文物数据
void print_info(int ord){
	if(count == 0){
		printf("错误：文物数据为空，无法打印！\n");
		return;
	}
	if(ord >= count){
		printf("错误：编号超出索引范围！\n");
	}
	artifact tmp = datas[ord];
	printf("==========================以下是该文物详细信息===========================\n");
	printf("序号%d:文物名称%s,属于%s类文物，材质为%s。\n",ord,tmp.name,tmp.type,tmp.material);
	printf("出土于%d年%d月%d日。为公元前%d年文物。\n",tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.era);
	printf("其宽%.3f厘米，高%.3f厘米,重%.3f克。\n完整程度大致为%.2f,出土地点：%s. \n",tmp.width,tmp.height,tmp.weight,tmp.sound,tmp.region);
}

// 增
void add_item(){
	if(count >= MAXSIZE-1){
		printf("错误：数据已满！\n");
		return;
	}
	artifact tmp;
	printf("请输入需要添加的文物名称：");
	cin>>tmp.name;
	printf("请输入文物出土地区：");
	cin>>tmp.region;
	printf("请输入文物年代（单个整数，如公元前2070年只需输入2070）：");
	cin>>tmp.era;
	printf("请输入文物出土年月日（格式:YYYY-MM-DD）： ");
	scanf("%d-%d-%d",&tmp.unearth.year,&tmp.unearth.month,&tmp.unearth.day);
	printf("请输入文物类别： ");
	cin>>tmp.type;
	printf("请输入文物材质：");
	cin>>tmp.material;
	printf("请输入文物宽、高（以空格分割的两个浮点数）： ");
	scanf("%f %f",&tmp.width,&tmp.height);
	printf("请输入文物质量： ");
	scanf("%f",&tmp.weight);
	printf("请输入文物大致的完整程度（0到1的浮点数）： ");
	scanf("%f",&tmp.sound);
	datas[count] = tmp;
	count ++;
	printf("新文物归档成功！\n");
	print_info(count-1);
}

// 删
void delete_item(bool by_typing = true,int loc = 0){
	if(count==0){
		printf("错误：文物数据为空，无法删除\n");
		return;
	}
	if(by_typing){
		printf("请输入需要删除的文物编号：");
		int ord;
		cin>>ord;
		for(int i=ord;i<count-1;i++){
			datas[i] = datas[i+1];
		}
		printf("已成功删除该文物数据.\n");
		count--;
	}
	else{
		for(int i=loc;i<count-1;i++){
			datas[i] = datas[i+1];
		}
		count--;
	}
}
// 改
void alter_item(){
	if(count == 0){
		printf("错误：数据为空，无法修改！\n");
		return;
	}
	artifact tmp;
	int ord;
	printf("请输入需要修改的文物编号：");
	cin>>ord;
	printf("请输入文物名称：");
	cin>>tmp.name;
	printf("请输入文物出土地区：");
	cin>>tmp.region;
	printf("请输入文物年代（单个整数，如公元前2070年只需输入2070）：");
	cin>>tmp.era;
	printf("请输入文物出土年月日（格式:YYYY-MM-DD）： ");
	scanf("%d-%d-%d",&tmp.unearth.year,&tmp.unearth.month,&tmp.unearth.day);
	printf("请输入文物类别： ");
	cin>>tmp.type;
	printf("请输入文物材质：");
	cin>>tmp.material;
	printf("请输入文物宽、高（以空格分割的两个浮点数）： ");
	scanf("%f %f",&tmp.width,&tmp.height);
	printf("请输入文物质量： ");
	scanf("%f",&tmp.weight);
	printf("请输入文物大致的完整程度（0到1的浮点数）： ");
	scanf("%f",&tmp.sound);
	datas[ord] = tmp;
	printf("成功修改！\n");
	print_info(ord);
}
// 按类别查找
void search_by_type(){
    if(count == 0){
        printf("错误：数据集为空，无法查找!\n");
        return;
    }
    printf("请输入文物类别：");
    string keyword;
    cin >> keyword;
    int cnt = 0;
    for(int i = 0; i < count; i++){
        if(strstr(datas[i].type, keyword.c_str()) != NULL){
            print_info(i);
            cnt++;
        }
    }
    if(cnt)
        printf("\n检索已完成。共发现%d个匹配结果.\n",cnt);
    else
        printf("很抱歉，系统无匹配结果。\n");
}

// 按材质查找
void search_by_mat(){
    if(count == 0){
        printf("错误：数据集为空，无法查找!\n");
        return;
    }
    printf("请输入文物材质：");
    string keyword;
    cin >> keyword;
    int cnt = 0;
    for(int i = 0; i < count; i++){
        if(strstr(datas[i].material, keyword.c_str()) != NULL){
            print_info(i);
            cnt++;
        }
    }
    if(cnt)
        printf("\n检索已完成。共发现%d个匹配结果.\n",cnt);
    else
        printf("很抱歉，系统无匹配结果。\n");
}

// 按名字查找
void search_by_name(){
	int cnt = 0;
	if(count == 0){
		printf("错误：数据集为空，无法查找!\n");
		return;
	}
	printf("请输入名称，系统会进行搜索：");
	char tmp_mat[101];
	cin>>tmp_mat;
	for(int i=0;i<count;i++){
		if(strstr(datas[i].name,tmp_mat) != NULL){
			print_info(i);
			cnt ++;
		}
	}
	if(cnt) printf("\n检索已完成。共发现%d个匹配结果.\n",cnt);
	else printf("很抱歉，系统无匹配结果。\n");
	printf("\n");
}

// 读取CSV
void read_csv(){
	printf("正在从%s中恢复全部数据...\n",SOURCE_FILE);
	artifact tmp;
	FILE *fptr = fopen(SOURCE_FILE,"r");
	char line[32767];
	count = -1;
	if(fptr == NULL){
		printf("文件打开失败，请检查同级目录下是否存在%s或文件是否被占用！\n",SOURCE_FILE);
		fclose(fptr);
		return;
	}
	while(fgets(line,32767,fptr)!=NULL){
		if(count==-1){
			count++;
			continue;
		}
		if(count==MAXSIZE){
			printf("数据已达到规定上限%d，故停止录入。\n",MAXSIZE);
			fclose(fptr);
			return;
		}
		sscanf(line," %101[^,],%d-%d-%d,%101[^,],%d,%20[^,],%20[^,],%f,%f,%f,%f",tmp.name,&tmp.unearth.year,&tmp.unearth.month,&tmp.unearth.day,tmp.region,&tmp.era,tmp.type,tmp.material,&tmp.width,&tmp.height,&tmp.weight,&tmp.sound);
		datas[count] = tmp;
		count++;
	}
	fclose(fptr);
	printf("数据录入成功!\n");
}
// 写CSV文件
void write_csv(){
	printf("正在写入数据...\n");
	if(count==0){
		printf("数据集为空，没有要保存的数据！\n");
		return;
	}
	FILE *fptr;
	fptr = fopen(SOURCE_FILE,"w");
	if(fptr==NULL){
		printf("错误：文件%s不存在、损坏或被占用！\n",SOURCE_FILE);
		fclose(fptr);
		return;
	}
	fprintf(fptr,"名称,出土时间,出土地区,文物年代,文物类别,材质,宽度,高度,重量,完整程度\n");
	for(int i=0;i<count;i++){
		artifact tmp = datas[i];
		fprintf(fptr,"%s,%d-%d-%d,%s,%d,%s,%s,%f,%f,%f,%f\n",tmp.name,tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.region,tmp.era,tmp.type,tmp.material,tmp.width,tmp.height,tmp.weight,tmp.sound);
		//printf("%s,%d-%d-%d,%s,%d,%s,%s,%f,%f,%f,%f\n",tmp.name,tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.region,tmp.era,tmp.type,tmp.material,tmp.width,tmp.height,tmp.weight,tmp.sound);
	}
	fclose(fptr);
	printf("在%s中写入成功。\n\n",SOURCE_FILE);
}
// 合法性检查
void rectify(){
	if(count == 0){
		cout<<"数据为空，无法检测合法性！\n";
		return;
	}
	// 用向量存放检查出来有问题的文物序号，便于添加。
	vector<int> year_illegal;
	vector<int> month_illegal;
	vector<int> day_illegal;
	vector<int> era_illegal;
	vector<int> sound_illegal;
	vector<int> weight_illegal;
	vector<int> height_illegal;
	vector<int> width_illegal;
	vector<int> data_missing;
	// 计算方差用于3θ检验（正态分布检验）
	float sum_width=0;
	float sum_height=0;
	float sum_weight=0;
	float sum_sq_width=0;
	float sum_sq_height=0;
	float sum_sq_weight=0;
	for(int i=0;i<count;i++){
		artifact tmp = datas[i];
		sum_width += tmp.width;
		sum_height += tmp.height;
		sum_weight += tmp.weight;
		sum_sq_width += tmp.width*tmp.width;
		sum_sq_height += tmp.height*tmp.height;
		sum_sq_weight += tmp.weight*tmp.weight;
	}
	float avr_width = sum_width/count;
	float avr_height = sum_height/count;
	float avr_weight = sum_weight/count;
	float vari_width = sum_sq_width/count - avr_width * avr_width;
	float vari_height = sum_sq_height/count - avr_height * avr_height;
	float vari_weight = sum_sq_weight/count - avr_weight * avr_weight;	
	// 准备就绪！！！
	cout<<"已开始合法性检测……"<<endl;	
	for(int i=0;i<count;i++){
		artifact tmp = datas[i];
		// 年份早于三星堆遗址第一批玉石器被发现的年份，晚于如今年份判非法
		if(!in_range(tmp.unearth.year,1929,2026)) year_illegal.push_back(i);
		// 月份超出1到12月范围
		else if(!in_range(tmp.unearth.month,1,12)) month_illegal.push_back(i);
		// 日期超出1到31范围
		else if(!in_range(tmp.unearth.day,1,31)) day_illegal.push_back(i);
		// 三星堆遗址年份范围在4500~2800 BC。文物年代超出这个范围就是非法
		if(!in_range(tmp.era,2800,4500)) era_illegal.push_back(i);
		// 完整度不是一个百分数（0到1）就非法
		if(!in_range(tmp.sound,0,1)) sound_illegal.push_back(i);
		// 材质名称地点和类别数据如果为空字符串就判非法
		if(tmp.name == "") data_missing.push_back(i);
		else if(tmp.type == "") data_missing.push_back(i);
		else if(tmp.region == "") data_missing.push_back(i);
		else if(tmp.material == "") data_missing.push_back(i);
		// 宽度高度重量不符合3θ原则就非法（假定文物的这三个参数服从正态分布）
		if(!mean_eval(vari_height,avr_height,tmp.height)) height_illegal.push_back(i);
		if(!mean_eval(vari_width,avr_width,tmp.width)) width_illegal.push_back(i);
		if(!mean_eval(vari_weight,avr_weight,tmp.weight)) weight_illegal.push_back(i);
	}
	printf("=======================文物数据合法性检验报告================================\n");
	printf("年月日合法性检测共检出%d、%d、%d个非法数据\n",year_illegal.size(),month_illegal.size(),day_illegal.size());
	printf("年代合法性检测共检出%d个非法数据\n",era_illegal.size());
	printf("完整度合法性检测共检出%d个非法数据\n",sound_illegal.size());
	printf("材质、名称、类别数据缺失检测共检出%d个非法数据\n",data_missing.size());
	printf("宽度3θ原则检测共检出%d个非法数据\n",width_illegal.size());
	printf("高度3θ原则检测共检出%d个非法数据\n",height_illegal.size());
	printf("重量3θ原则检测共检出%d个非法数据\n",weight_illegal.size());
	printf("请选择操作（1为数据清洗，2为打印，3为全部删除，其他为跳过。）：");
	int judge;
	cin>>judge;
	switch(judge){
		case 1:{
			cout<<"数据清洗已开始。"<<endl;
			cout<<"超出范围的数据将会填充上限或下限。宽度高度重量将会填充均值,日期将会填充1986-01-01.\n";
			for(int i:year_illegal){
				datas[i].unearth.year = 1986;
			}
			for(int i:month_illegal){
				datas[i].unearth.month = 1;
			}
			for(int i:day_illegal){
				datas[i].unearth.day = 1;
			}
			for(int i:era_illegal){
				int tmp = datas[i].era;
				if(tmp > 4500) datas[i].era = 4500;
				if(tmp < 2800) datas[i].era = 2800;
			}
			for(int i:sound_illegal){
				float tmp = datas[i].sound;
				if(tmp > 1) datas[i].sound = 1;
				if(tmp < 0) datas[i].sound = 0;
			}
			for(int i:data_missing){
				artifact tmp = datas[i];
				if(tmp.name == "") strcpy(datas[i].name,"默认文物");
				else if(tmp.type == "") strcpy(datas[i].type , "未分类文物");
				else if(tmp.region == "") strcpy(datas[i].region , "待定");
				else if(tmp.material == "") strcpy(datas[i].material , "待检测");
			}
			if(height_illegal.size()){
				float avr_height = 0;
				for(int i=0;i<count;i++){
					avr_height += datas[i].height;
				}
				avr_height = avr_height/count;
				for(int i:height_illegal){
					datas[i].height = avr_height;
				}
			}
			if(weight_illegal.size()){
				float avr_weight = 0;
				for(int i=0;i<count;i++){
					avr_weight += datas[i].weight;
				}
				avr_weight = avr_weight/count;
				for(int i:weight_illegal){
					datas[i].weight = avr_weight;
				}
			}
			if(width_illegal.size()){
				float avr_width = 0;
				for(int i=0;i<count;i++){
					avr_width += datas[i].width;
				}
				avr_width = avr_width/count;
				for(int i:width_illegal){
					datas[i].width = avr_width;
				}
			}
			cout<<"数据清洗完成。"<<endl;
			break;
		}
		case 2:{
			// 用无序容器，便于快速检测是否写了
			unordered_set<int> written;
			artifact tmp;
			FILE *fptr = fopen(ABNORMAL_VALUE_FILE,"w");
			fprintf(fptr,"名称,出土时间,出土地区,文物年代,文物类别,材质,宽度,高度,重量,完整程度\n");
			cout<<"正在将所有非法数据保存到表"<<ABNORMAL_VALUE_FILE<<"中"<<endl;
			for(int i:year_illegal){
				if(written.find(i)==written.end()){
					tmp = datas[i];
					fprintf(fptr,"%s,%d-%d-%d,%s,%d,%s,%s,%f,%f,%f,%f\n",tmp.name,tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.region,tmp.era,tmp.type,tmp.material,tmp.width,tmp.height,tmp.weight,tmp.sound);
					written.emplace(i);
				}
			}
			for(int i:month_illegal){
				if(written.find(i)==written.end()){
					tmp = datas[i];
					fprintf(fptr,"%s,%d-%d-%d,%s,%d,%s,%s,%f,%f,%f,%f\n",tmp.name,tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.region,tmp.era,tmp.type,tmp.material,tmp.width,tmp.height,tmp.weight,tmp.sound);
					written.emplace(i);
				}
			}
			for(int i:day_illegal){
				if(written.find(i)==written.end()){
					tmp = datas[i];
					fprintf(fptr,"%s,%d-%d-%d,%s,%d,%s,%s,%f,%f,%f,%f\n",tmp.name,tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.region,tmp.era,tmp.type,tmp.material,tmp.width,tmp.height,tmp.weight,tmp.sound);
					written.emplace(i);
				}
			}
			for(int i:era_illegal){
				if(written.find(i)==written.end()){
					tmp = datas[i];
					fprintf(fptr,"%s,%d-%d-%d,%s,%d,%s,%s,%f,%f,%f,%f\n",tmp.name,tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.region,tmp.era,tmp.type,tmp.material,tmp.width,tmp.height,tmp.weight,tmp.sound);
					written.emplace(i);
				}
			}
			for(int i:sound_illegal){
				if(written.find(i)==written.end()){
					tmp = datas[i];
					fprintf(fptr,"%s,%d-%d-%d,%s,%d,%s,%s,%f,%f,%f,%f\n",tmp.name,tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.region,tmp.era,tmp.type,tmp.material,tmp.width,tmp.height,tmp.weight,tmp.sound);
					written.emplace(i);
				}
			}
			for(int i:data_missing){
				if(written.find(i)==written.end()){
					tmp = datas[i];
					fprintf(fptr,"%s,%d-%d-%d,%s,%d,%s,%s,%f,%f,%f,%f\n",tmp.name,tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.region,tmp.era,tmp.type,tmp.material,tmp.width,tmp.height,tmp.weight,tmp.sound);
					written.emplace(i);
				}
			}
			for(int i:height_illegal){
				if(written.find(i)==written.end()){
					tmp = datas[i];
					fprintf(fptr,"%s,%d-%d-%d,%s,%d,%s,%s,%f,%f,%f,%f\n",tmp.name,tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.region,tmp.era,tmp.type,tmp.material,tmp.width,tmp.height,tmp.weight,tmp.sound);
					written.emplace(i);
				}
			}
			for(int i:weight_illegal){
				if(written.find(i)==written.end()){
					tmp = datas[i];
					fprintf(fptr,"%s,%d-%d-%d,%s,%d,%s,%s,%f,%f,%f,%f\n",tmp.name,tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.region,tmp.era,tmp.type,tmp.material,tmp.width,tmp.height,tmp.weight,tmp.sound);
					written.emplace(i);
				}
			}
			for(int i:width_illegal){
				if(written.find(i)==written.end()){
					tmp = datas[i];
					fprintf(fptr,"%s,%d-%d-%d,%s,%d,%s,%s,%f,%f,%f,%f\n",tmp.name,tmp.unearth.year,tmp.unearth.month,tmp.unearth.day,tmp.region,tmp.era,tmp.type,tmp.material,tmp.width,tmp.height,tmp.weight,tmp.sound);
					written.emplace(i);
				}
			}
			cout<<"成功保存所有非法数据条目。"<<endl;
			break;
		}
		case 3:{
			cout<<"\n";
			printf("你真的确定要删除所有非法数据(不含不符3θ检验的)？此操作不可逆(y/n)：");
			char d;
			cin>>d;
			if(d=='n') break;
			else if(d=='y'){
				for(int i:year_illegal){
					delete_item(false,i);
				}
				for(int i:month_illegal){
					delete_item(false,i);
				}
				for(int i:day_illegal){
					delete_item(false,i);
				}
				for(int i:era_illegal){
					delete_item(false,i);
				}
				for(int i:sound_illegal){
					delete_item(false,i);
				}
				for(int i:data_missing){
					delete_item(false,i);
				}
				}
				cout<<"删除成功\n";
			break;
		}
		default:{
			printf("问题已忽略！\n");
			break;
		}
	}
	
}
// 均值计算
void mean_calc(){
	if(count == 0){
		cout<<"数据为空，无法计算！\n";
		return;
	}
	float sum_width=0;
	float sum_height=0;
	float sum_weight=0;
	for(int i=0;i<count;i++){
		artifact tmp = datas[i];
		sum_width += tmp.width;
		sum_height += tmp.height;
		sum_weight += tmp.weight;
	}
	printf("计算完成！\n");
	printf("平均宽度：%.2f\n平均高度：%.2f\n平均重量：%.2f\n",sum_width/count,sum_height/count,sum_weight/count);
}
// 方差计算
void vari_calc(){
	if(count == 0){
		cout<<"数据为空，无法计算！\n";
		return;
	}
	float sum_width=0;
	float sum_height=0;
	float sum_weight=0;
	float sum_sq_width=0;
	float sum_sq_height=0;
	float sum_sq_weight=0;
	for(int i=0;i<count;i++){
		artifact tmp = datas[i];
		sum_width += tmp.width;
		sum_height += tmp.height;
		sum_weight += tmp.weight;
		sum_sq_width += tmp.width*tmp.width;
		sum_sq_height += tmp.height*tmp.height;
		sum_sq_weight += tmp.weight*tmp.weight;
	}
	float avr_width = sum_width/count;
	float avr_height = sum_height/count;
	float avr_weight = sum_weight/count;
	float vari_width = sum_sq_width/count - avr_width * avr_width;
	float vari_height = sum_sq_height/count - avr_height * avr_height;
	float vari_weight = sum_sq_weight/count - avr_weight * avr_weight;		
	printf("计算完成！\n");
	printf("宽度方差：%.2f\n高度方差：%.2f\n重量方差：%.2f\n",vari_width,vari_height,vari_weight);
}
// 导入其他表，合并数据
void combine_data(){
	char path[101];
	printf("请输入需要合并的数据文件名：");
	cin>>path;
	FILE *fptr = fopen(path,"r");
	char line[32767];
	printf("表是否包含表头？(y/n):");
	char d;
	cin>>d;
	int idx;
	if(d == 'y') idx = -1;
	else idx = 0;
	if(fptr == NULL){
		printf("文件打开失败，请检查同级目录下是否存在%s或文件是否被占用！\n",path);
		fclose(fptr);
		return;
	}
	artifact tmp;
	while(fgets(line,32767,fptr)!=NULL){
		if(idx==-1){
			idx = 0;
			continue;
		}
		if(count+idx==MAXSIZE){
			printf("数据已达到规定上限%d，故停止录入。\n",MAXSIZE);
			fclose(fptr);
			return;
		}
		sscanf(line," %101[^,],%d-%d-%d,%101[^,],%d,%20[^,],%20[^,],%f,%f,%f,%f",tmp.name,&tmp.unearth.year,&tmp.unearth.month,&tmp.unearth.day,tmp.region,&tmp.era,tmp.type,tmp.material,&tmp.width,&tmp.height,&tmp.weight,&tmp.sound);
		datas[count+idx] = tmp;
		idx++;
	}
	count += idx;
	fclose(fptr);
	printf("数据合并成功，共新增%d条新的数据.\n",idx);
}
// 打印菜单
void menu()
{
    if(logged){
		printf("===================欢迎使用三星堆博物馆文物档案系统！====================\n");
		printf("系统内已归档文物%d件。\n",count);
	    printf("用户名：%s\n",account);
	    printf(" 1.新增文物     2. 删除文物数据     3. 修改文物数据\n");
	    printf(" 4.按类别查询   5. 按材质查询       6. 按名称查询\n");
	    printf(" 7.检测数据合法 8. 计算均值         9. 计算方差\n");
	    printf(" 10.恢复数据   11. 导入其他馆数据   12.保存数据\n");
	    printf(" 13.登出\n");
	    printf("=========================================================================\n");
	}
	else{
		printf("===================欢迎使用三星堆博物馆文物档案系统！====================\n");
	    printf("您现在还未登陆哦！\n");
	    printf(" 13. 登陆\n");
	    printf(" 4.按类别查询   5. 按材质查询       6. 按名称查询\n");
	    printf("=========================================================================\n");
	}
}
// 登录
void login(void){
	char name[101],passwd[101],tname[101],tpasswd[101];
	printf("请输入用户名：");
	cin>>name;
	printf("请输入密码：");
	cin>>passwd;
	FILE *fptrn,*fptrp;
	fptrn = fopen("usernames.txt","r");
	fptrp = fopen("passwords.txt","r");
	if(fptrn==NULL || fptrp==NULL){
		printf("错误：用户数据为空!\n");
		return;
	}
	while(fgets(tname,101,fptrp)!=NULL && fgets(tpasswd,101,fptrn)!=NULL){
		tname[strlen(tname)-1] = '\0';
		tpasswd[strlen(tpasswd)-1] = '\0';
		if(strcmp(passwd,tname)==0&&strcmp(name,tpasswd)==0){
			printf("登录成功\n");
			strcpy(account,name);
			logged = true;
			return;
		}
	}
	fclose(fptrn);
	fclose(fptrp);
	printf("用户名或密码错误\n");
}
// 登出
void logout(){
	if(logged){
		logged = !logged;
		printf("已登出，欢迎再次使用本系统。\n");
	}
}
// 主函数
int main(void){
	int choice;
	 while (1) {
	        menu();
	        printf("请选择操作（0-13）：");
	        if (scanf("%d", &choice) != 1) {
	            printf("输入非法，请重新选择\n");
	            if (getchar() == EOF) {     /* 输入结束就退出，避免死循环 */
	                printf("输入结束，程序退出。\n");
	                return 0;
	            }
	            continue;
	        }
	        switch (choice) {
	        	case 1:{
	        		if(logged) add_item();
	        		else printf("非法操作，请先登录\n");
	        		break;
				}
				case 2:{
					if(logged) delete_item();
					else printf("非法操作，请先登录\n");
					break;
				}
				case 3:{
					if(logged) alter_item();
					else printf("非法操作，请先登录\n");
					break;
				}
				case 4:{
					search_by_type();
					break;
				}
				case 5:{
					search_by_mat();
					break;
				}
				case 6:{
					search_by_name();
					break;
				}
				case 7:{
					if(logged) rectify();
					else printf("非法操作，请先登录\n");
					break;
				}
				case 8:{
					mean_calc();
					break;
				}
				case 9:{
					vari_calc();
					break;
				}
				
				case 10:{
					if(logged) read_csv();
					else printf("非法操作，请先登录\n");
					break;
				}
				case 11:{
					if(logged) combine_data();
					else printf("非法操作，请先登录\n");
					break;
				}
				case 12:{
					if(logged) write_csv();
					else printf("非法操作，请先登录\n");
					break;
				}
	        	case 13:{
	        		if(!logged) login();
	        		else logout();
	        		break;
				}				
				case 0:{
					printf("欢迎下次使用，再见。");
					return 0;
				}
				
	        }
	 }
	return 0;
}
