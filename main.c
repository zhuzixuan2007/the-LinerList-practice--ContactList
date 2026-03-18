#include"Contact.h"

int main() {

	pList L;
	Init(&L);
	load_contacts("Contact.txt", L);
	while (1)
	{
		
		printf("**********************\n");
		printf("**********************\n");
		printf("****朱子轩的通讯录****\n");
		printf("***1.添加   2.显示****\n");
		printf("***3.删除   4.排序****\n");
		printf("***5.查找   6.退出****\n");
		printf("**********************\n");
		printf("**********************\n");
		int num;
		
		printf("请输入您要进行的操作：");
		scanf("%d", &num);
		if (num == 1)
		{
			create(L);    
		}
		if (num == 2)
		{
			int length = Listlength(L);
			printf("您的通讯中有%d个联系人\n", length);
			print(L);
		}
		if (num == 3)
		{
			int index = 0;
			printf("请输入你要删除的联系人的序号：");
			scanf("%d", &index);
			delete(L, index);
			printf("删除成功！");
		}
		if(num==4)
		{
			printf("排序方式为按照年龄大小从小到大\n");
			printf("更多功能敬请期待！\n");
			sort(L);
			printf("排序成功！");


		}
		if (num == 5)
		{
			printf("选择你要查找的方式：（1.电话查找 2.名字查找）");
			int choice;
			scanf("%d", &choice);
			if (choice == 1)
			{
				printf("请输入您要查找的电话号码：");
				int tele;
				scanf("%d",&tele);
				find_through_num(L, tele);
			}
			else
			{
				printf("请输入您要查找的联系人：");
				char name[20];
				scanf("%s", name);
				find_through_name(L, name);

			}
			
		}
		if (num == 6)
		{
			free(L);
			exit(0);
		}
			
		



	}
}