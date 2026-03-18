#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct people {
	char name[20];
	int telenum;
	int age;
	struct people* next;//不能写成pNode*next,因为在结构体内部其还未定义
}pNode, * pList;

typedef struct {
	char name[20];
	int telenum;
	int age;
} ContactData;


void Init(pList*L)
{
	*L = (pList)malloc(sizeof(pNode));
	(*L)->next = NULL;

	
}
int load_contacts(const char* filename, pList L)
{
	FILE* fp = fopen(filename, "rb");
	if (!fp) return 0;
	ContactData d;
	pNode* tail = L;
	while (fread(&d, sizeof d, 1, fp) == 1) {
		pNode* node = (pNode*)malloc(sizeof * node);
		if (!node) { fclose(fp); return -1; }
		strncpy(node->name, d.name, sizeof node->name - 1);
		node->name[sizeof node->name - 1] = '\0';
		node->telenum = d.telenum;
		node->age = d.age;
		node->next = NULL;
		tail->next = node;
		tail = node;
	}
	fclose(fp);
	return 1;
}
int save_contacts(const char* filename, pList L)
{
	FILE* fp = fopen(filename, "wb");
	if (!fp) return -1;
	ContactData d;
	pNode* p = L->next;
	while (p) {
		memset(&d, 0, sizeof d);
		strncpy(d.name, p->name, sizeof d.name - 1);
		d.telenum = p->telenum;
		d.age = p->age;
		if (fwrite(&d, sizeof d, 1, fp) != 1) {
			fclose(fp);
			return -2;
		}
		p = p->next;
	}
	fclose(fp);
	return 0;
}
void create(pList L)
{
	


	int count = 1;
	while (1)
	{
		if(count>=2)
		{ 
			printf("您要继续录入吗？(Y/N)\n");
			char c;
			getchar();
			scanf("%c", &c);
			if (c == 'N')
			{
				break;
			}
		}								
		printf("**************************\n");
		pNode* people = (pNode*)malloc(sizeof(pNode));
		printf("请输入联系人姓名：\n");
		scanf("%s", people->name);
		printf("请输入联系人电话：\n");
		scanf("%d", &people->telenum);
		printf("请输入联系人年龄：\n");
		scanf("%d", &people->age);
		people->next = L->next;
		L->next = people;
		printf("已完成%d个联系人的录入!\n", count);
		count++;
		printf("***************************\n");
	
		

	}
	save_contacts("Contact.txt", L);
	
}

int Listlength(pList L)
{
	
	pNode* p = L;
	int count = 0;
	while (p->next != NULL)
	{
		count++;
		p = p->next;
	}

	return count;
}


void print(pList L)
{
	
	int count = 1;
	pNode* p = L->next;
	while (p != NULL)
	{
		printf("%d.******************\n",count);
		printf("*联系人姓名：%s\n", p->name);
		printf("*联系人电话：%d\n", p->telenum);
		printf("*联系人年龄：%d\n", p->age);
		printf("*******************\n");
		count++;
		p = p->next;
	}
}

void delete(pList L,int index)
{
	pNode* pre = L;
	int i = 0;
	while (pre->next != NULL && i < index - 1)
	{
		pre = pre->next;
		i++;
	}
	if (pre->next == NULL)
	{
		printf("删除的位置不合理！");
		return 0;
	}
	pNode* p = pre->next;
	pre->next = p->next;
	p->next = NULL;

	free(p);
	save_contacts("Contact.txt", L);
}

void sort(pList L)
{
	// 如果链表为空或只有一个节点，无需排序
	if (L == NULL || L->next == NULL || L->next->next == NULL) {
		printf("联系人数量不足，无需排序！\n");
		return;
	}

	int length = Listlength(L);
	
	for (int i = 0; i < length - 1; i++) {
		pNode* hind = L;          
		pNode* mid = L->next;     
		pNode* front = mid->next; 
		int swapped = 0;          

		
		for (int j = 0; j < length - i - 1; j++) {
			
			if (front->age < mid->age) {
			
				hind->next = front;
				mid->next = front->next;
				front->next = mid;
				hind = front;
				
				swapped = 1;       
				front = mid->next; 
			}
			else {
				
				hind = hind->next;
				mid = mid->next;
				front = front->next;
			}
		}
		
		if (!swapped) {
			break;
		}
	}
	
	save_contacts("Contact.txt", L);

}

void find_through_num(pList L,int data)
{
	pNode* p = L->next;
	while (p != NULL&&p->telenum!=data)
	{
		p = p->next;
	}
	if (p == NULL)
	{
		printf("没有您要找的联系人");
		return;
	}
	printf("联系人姓名：%s\n", p->name);
	printf("联系人电话：%d\n", p->telenum);
	printf("联系人年龄：%d\n", p->age);


}

void find_through_name(pList L, char name[])
{
	pNode* p = L->next;
	while (p != NULL && strcmp(name, p->name) != 0)
	{
		p = p->next;
	}
	if(p==NULL)
    {
		printf("没有您要找的联系人：");
		return;

	}
	printf("联系人姓名：%s\n", p->name);
	printf("联系人电话：%d\n", p->telenum);
	printf("联系人年龄：%d\n", p->age);

}