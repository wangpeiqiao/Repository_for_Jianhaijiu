#include "student_manager.h"

#define MAX_STRING_LEN 20  // 账号密码最大长度20

bool login_status = false;

void login_in() {
    char default_user[] = "root";
    char defualt_pwd[] = "root";

    char *user = (char *)malloc(MAX_STRING_LEN);
    char *pwd = (char *)malloc(MAX_STRING_LEN);
    memset(user, 0, MAX_STRING_LEN);
    memset(pwd, 0, MAX_STRING_LEN);

    printf("请输入用户名: ");
    scanf("%s", user);
    printf("请输入密码: ");
    scanf("%s", pwd);

    if (memcmp(default_user, user, strlen(user)) == 0 && memcmp(defualt_pwd, pwd, strlen(pwd)) == 0) {
        printf("登陆成功!\n");
        login_status = true;
    } else {
        printf("登陆失败!\n");
    }
    return;
}

static void print_student_info(linknode_t *st) {
    printf("|%d\t| %s\t| %s\t| %d\t| %.1f\t|\n", st->data.id, st->data.name,st->data.sex,st->data.age,st->data.score);
}

void insert_student(linknode_t *_head) {
    datatype_t st = {0};

    printf("=====================================================\n");
    printf("请输入学生的信息 【学号 姓名 性别 年龄 分数】：");
    scanf("%d%19s%19s%d%lf", &(st.id), st.name, st.sex, &(st.age), &(st.score));
    while(getchar() != '\n');

    linknode_t *p = search_linklist(_head, st.id);
    if (p != NULL) {
        printf("已经存在学号=%d号学生，请重新输入！\n", st.id);
        return;
    }
    insert_tail_linklist(_head, st);
    printf("插入成功！\n");
    return;
}
        
void display_student(linknode_t *head)
{
        linknode_t *p = head->next;

        printf("===========================学生信息表==========================\n");
        printf("---------------------------------------------------------------\n");
        printf("|学号\t| 姓名\t| 性别\t| 年龄\t| 分数\t|\n");
        while(p != NULL)
        {
                print_student_info(p);
                p = p->next;
        }
        printf("---------------------------------------------------------------\n");
        return ;
}

void find_student(linknode_t *head) {
    int id = 0;
    printf("请输入要查找的学生编号： ");
    scanf("%d", &id);
    linknode_t *p = search_linklist(head, id);
    if (p == NULL) {
        printf("---------------------------------------------------------------\n");
        printf("编号输入错误！\n");
        printf("---------------------------------------------------------------\n");
    } else {
        printf("---------------------------------------------------------------\n");
        printf("|学号\t| 姓名\t| 性别\t| 年龄\t| 分数\t|\n");
        print_student_info(p);
        printf("---------------------------------------------------------------\n");
    }
    return;
}

static void display_update_info()
{
        printf(" ┏━━━━━━━━━━━━━━━━━━━━━━━┓ \n");
        printf(" ┃        学生信息       ┃ \n");
        printf(" ┣━━━━━━━━━━━━━━━━━━━━━━━┫ \n");
        printf(" ┃      1. 修改学号      ┃ \n");
        printf(" ┃      2. 修改姓名      ┃ \n");
        printf(" ┃      3. 修改性别      ┃ \n");
        printf(" ┃      4. 修改年龄      ┃ \n");
        printf(" ┃      5. 修改分数      ┃ \n");
        printf(" ┃      6. 退出          ┃ \n");
        printf(" ┗━━━━━━━━━━━━━━━━━━━━━━━┛\n");
        return ;
}


static void update_student_info(linknode_t *st) {
    int num;
    display_update_info();
loop:
    printf("请输入要修改的信息类别：");
    scanf("%d", &num);
    
    if (num < 1 || num > 6) {
        printf("输入的信息类别有误！\n");
        goto loop;
    }

    switch (num)
    {
    case 1:
        printf("请输入修改后的学生编号： ");
        int new_id;
        scanf("%d", &new_id);
        st->data.id = new_id;
        break;
    case 2:
        char new_name[20] = {0};
        printf("请输入修改后的学生姓名： ");
        scanf("%19s", new_name);
        memset(st->data.name, 0, sizeof(st->data.name));
        strcpy_s(st->data.name, sizeof(st->data.name), new_name);
        break;
    case 3:
        char new_sex[20] = {0};
        printf("请输入修改后的学生性别： ");
        scanf("%19s", new_sex);
        memset(st->data.sex, 0, sizeof(st->data.sex));
        strcpy_s(st->data.sex, sizeof(st->data.sex), new_sex);
        break;
    case 4:
        printf("请输入修改后的学生年龄： ");
        int new_age;
        scanf("%d", &new_age);
        st->data.age = new_age;
        break;
    case 5:
        printf("请输入修改后的学生成绩： ");
        int new_score;
        scanf("%lf", &new_score);
        st->data.score = new_score;
        break;
    case 6:
        printf("退出！\n");
        return;
    default:
        break;
    }
    printf("修改成功！\n");
    return;
}

void update_student(linknode_t *head) {
    int id;
    printf("请输入要修改的学生编号： ");
    scanf("%d", &id);
    linknode_t *p = search_linklist(head, id);
    if (p == NULL) {
        printf("---------------------------------------------------------------\n");
        printf("编号输入错误！\n");
        printf("---------------------------------------------------------------\n");
    } else {
        update_student_info(p);
    }
    return;
}

void delete_student(linknode_t *head) {
    printf("请输入要删除的学生编号： ");
    int id;
    scanf("%d", &id);
    int ret = delete_data_linklist(head, id);
    if (ret == -1) {
        printf("学生信息数据为空，删除无效！\n");
    } else if (ret == -2) {
        printf("编号为%d的学生不存在，请重新输入！\n", id);
    } else {
        printf("删除编号为%d的学生成功！\n", id);
    }
    return;
}