#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
typedef struct {
	char name[30];   // 道具名称
	int attack;      // 攻击加成
	int defense;     // 防御加成
	int isOwned;     // 是否拥有（0=未拥有，1=已拥有）
} Item;

// 玩家角色结构体
typedef struct {
	char name[20];   // 玩家姓名
	int hp;          // 生命值
	int attack;      // 基础攻击
	int defense;     // 基础防御
	int scene;       // 当前所在场景（1=森林，2=山洞，3=Boss房）
	Item bag[3];     // 道具背包
} Player;

// 怪物结构体
typedef struct {
	char name[30];   // 怪物名称
	int hp;          // 怪物生命值
	int attack;      // 怪物攻击
	int dropItemIdx; // 掉落道具索引
} Monster;

// 全局变量：游戏数据
Player player;
Monster monsters[3] = {
	{"森林野狼", 30, 8, 0},    // 场景1怪物，掉落第0个道具
	{"山洞蝙蝠", 45, 12, 1},   // 场景2怪物，掉落第1个道具
	{"暗黑石像", 80, 20, 2}    // 场景3Boss，掉落第2个道具
};
Item defaultItems[3] = {
	{"生锈的剑", 5, 0, 0},     // 攻击+5
	{"皮甲", 0, 4, 0},         // 防御+4
	{"勇者之盾", 2, 8, 0}      // 攻击+2，防御+8
};
void initGame();          // 初始化游戏
void createPlayer();      // 创建角色
void saveProgress();      // 保存游戏进度
int loadProgress();       // 读取游戏进度
void displayStatus();     // 显示玩家状态
void exploreScene();      // 探索当前场景
void fightMonster(Monster *mon); // 战斗怪物
void gameMenu();          // 游戏主菜单

int main() {
	int choice;
	system("cls");
	printf("==================== 文字冒险游戏 ====================\n");
	printf("1. 新游戏\n");
	printf("2. 读取存档\n");
	printf("请选择：");
	scanf("%d", &choice);
	getchar(); // 吸收回车键
	
	if (choice == 2 && loadProgress()) {
		printf("存档读取成功！\n");
		Sleep(1500);
	} else {
		createPlayer(); // 新建角色
		initGame();     // 初始化游戏数据
	}
	
	// 游戏主循环
	while (1) {
		system("cls");
		gameMenu();
		printf("请输入操作：");
		scanf("%d", &choice);
		getchar();
		
		switch (choice) {
			case 1: displayStatus(); break;
			case 2: exploreScene(); break;
			case 3: saveProgress(); break;
			case 4: 
			printf("感谢游玩，再见！\n");
			return 0;
			default: printf("输入错误，请重新选择！\n");
		}
		system("pause"); // 暂停等待用户确认
	}
}

// 初始化游戏：设置道具背包与初始场景
void initGame() {
	// 初始化背包
	memcpy(player.bag, defaultItems, sizeof(defaultItems));
	player.scene = 1; // 初始场景：森林
	player.hp = 100;  // 初始生命值
	player.attack = 10; // 初始攻击
	player.defense = 5; // 初始防御
}

// 创建角色：输入玩家姓名
void createPlayer() {
	system("cls");
	printf("请输入你的角色名称：");
	fgets(player.name, 20, stdin);
	// 去除fgets读取的换行符
	player.name[strcspn(player.name, "\n")] = '\0';
	printf("角色「%s」创建成功！即将进入森林冒险...\n", player.name);
	Sleep(1500);
}

// 保存游戏进度：将Player结构体写入文件
void saveProgress() {
	FILE *fp;
	if ((fp = fopen("adventure_save.dat", "wb")) == NULL) {
		printf("存档保存失败！\n");
		return;
	}
	// 写入玩家数据
	fwrite(&player, sizeof(Player), 1, fp);
	fclose(fp);
	printf("存档保存成功！\n");
}

// 读取游戏进度
int loadProgress() {
	FILE *fp;
	if ((fp = fopen("adventure_save.dat", "rb")) == NULL) {
		printf("未找到存档文件！\n");
		return 0;
	}
	// 读取玩家数据到结构体
	fread(&player, sizeof(Player), 1, fp);
	fclose(fp);
	return 1;
}

// 显示玩家当前状态（姓名、属性、背包）
void displayStatus() {
	system("cls");
	printf("==================== 角色状态 ====================\n");
	printf("姓名：%s\n", player.name);
	printf("生命值：%d\n", player.hp);
	// 计算总攻击
	int totalAtk = player.attack;
	// 计算总防御
	int totalDef = player.defense;
	for (int i = 0; i < 3; i++) {
		if (player.bag[i].isOwned) {
			totalAtk += player.bag[i].attack;
			totalDef += player.bag[i].defense;
		}
	}
	printf("总攻击：%d（基础%d+道具%d）\n", totalAtk, player.attack, totalAtk - player.attack);
	printf("总防御：%d（基础%d+道具%d）\n", totalDef, player.defense, totalDef - player.defense);
	printf("\n【背包道具】\n");
	int hasItem = 0;
	for (int i = 0; i < 3; i++) {
		if (player.bag[i].isOwned) {
			printf("- %s（攻+%d，防+%d）\n", player.bag[i].name, player.bag[i].attack, player.bag[i].defense);
			hasItem = 1;
		}
	}
	if (!hasItem) printf("暂无道具\n");
	printf("==================================================\n");
}
void fightMonster(Monster *mon) {
	system("cls");
	printf("遭遇怪物：%s！\n", mon->name);
	printf("怪物属性：生命值%d，攻击%d\n", mon->hp, mon->attack);
	Sleep(1000);
	
	int playerAtk = player.attack;
	int playerDef = player.defense;
	// 计算玩家总属性（含道具加成）
	for (int i = 0; i < 3; i++) {
		if (player.bag[i].isOwned) {
			playerAtk += player.bag[i].attack;
			playerDef += player.bag[i].defense;
		}
	}
	
	int monHp = mon->hp;
	int playerHp = player.hp;
	// 战斗循环
	while (1) {
		// 玩家攻击
		int damage = playerAtk - (mon->attack / 3); // 怪物防御
		if (damage < 1) damage = 1;
		monHp -= damage;
		printf("\n你对%s造成%d点伤害！\n", mon->name, damage);
		if (monHp <= 0) {
			printf("恭喜！成功击败%s！\n", mon->name);
			// 获得掉落道具
			int itemIdx = mon->dropItemIdx;
			if (!player.bag[itemIdx].isOwned) {
				player.bag[itemIdx].isOwned = 1;
				printf("获得道具：%s（攻+%d，防+%d）\n", 
					player.bag[itemIdx].name, 
					player.bag[itemIdx].attack, 
					player.bag[itemIdx].defense);
			} else {
				printf("未获得新道具（已拥有该道具）\n");
			}
			// 恢复部分生命值
			player.hp = playerHp + 15;
			if (player.hp > 100) player.hp = 100;
			printf("生命值恢复至%d\n", player.hp);
			// 推进场景（击败Boss后通关）
			if (player.scene == 3) {
				printf("\n==================== 游戏通关 ====================\n");
				printf("你成功击败暗黑石像，拯救了这片土地！\n");
				exit(0);
			} else {
				player.scene++;
				printf("当前场景已切换至：%s\n", player.scene == 2 ? "山洞" : "Boss房");
			}
			break;
		}
		
		// 怪物反击
		Sleep(1000);
		int monDamage = mon->attack - playerDef;
		if (monDamage < 1) monDamage = 1;
		playerHp -= monDamage;
		printf("%s对你造成%d点伤害！你的生命值：%d\n", mon->name, monDamage, playerHp);
		if (playerHp <= 0) {
			printf("你被%s击败了！游戏结束...\n", mon->name);
			exit(0);
		}
		Sleep(1000);
	}
}

// 探索当前场景
void exploreScene() {
	system("cls");
	char *sceneName[] = {"", "森林", "山洞", "Boss房"};
	printf("当前场景：%s\n", sceneName[player.scene]);
	printf("1. 四处探索\n");
	printf("2. 返回主菜单\n");
	printf("请选择：");
	int choice;
	scanf("%d", &choice);
	getchar();
	
	if (choice == 1) {
		printf("\n正在探索%s...\n", sceneName[player.scene]);
		Sleep(2000);
		// 随机触发事件
		int randEvent = rand() % 10;
		if (randEvent < 7) {
			// 遇怪
			fightMonster(&monsters[player.scene - 1]);
		} else {
			printf("安全探索，未遇到怪物！\n");
			// 少量恢复生命值
			player.hp += 5;
			if (player.hp > 100) player.hp = 100;
			printf("生命值恢复至%d\n", player.hp);
		}
	}
}

// 游戏主菜单
void gameMenu() {
	printf("==================== 冒险菜单 ====================\n");
	printf("当前场景：%s\n", player.scene == 1 ? "森林" : (player.scene == 2 ? "山洞" : "Boss房"));
	printf("1. 查看角色状态\n");
	printf("2. 探索当前场景\n");
	printf("3. 保存游戏进度\n");
	printf("4. 退出游戏\n");
	printf("==================================================\n");
}
