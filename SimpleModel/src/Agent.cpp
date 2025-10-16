#include "repast_hpc/AgentId.h"

#include "Agent.h"

Agent::Agent(repast::AgentId id): id_(id) {}

Agent::~Agent() {}


// 1.getNumber()作用：返回代理的当前数字
// 用途：允许其他代理查询这个代理的数字值
double Agent::getNumber() { return myNumber; }

// 2.getWinningPercentage() 作用：计算并返回胜率
// 特点：包含安全检查，处理零除问题
// 返回：胜率（赢的次数/总游戏次数）
double Agent::getWinningPercentage() {
	if (totalPlay==0) //to avoid division by 0
		return 0;
	else
		return (double)totalWin / (double)totalPlay; //both are int so have to cast to double before division (so that it is not integer division)
}

// 3.pickNumber()作用：为代理随机生成一个新数字
// 使用：Repast模拟框架的随机数生成器
// 范围：生成0到1之间的随机double值
void Agent::pickNumber() {
	myNumber = repast::Random::instance()->nextDouble();
}

// 4.play()
void Agent::play(repast::SharedContext<Agent>* context) {
	std::vector<Agent*> agents;
	context->selectAgents(2, agents); //pick 2 random agents
	std::vector<Agent*>::iterator it = agents.begin();
	while(it != agents.end()){
		totalPlay++;
		if (myNumber > (*it)->getNumber()) { //compare numbers
			totalWin++;
			std::cout << "Agent " << id_ << "\t>\t" << "Agent " << (*it)->getId() << std::endl;
		} else {
			std::cout << "Agent " << id_ << "\t<\t" << "Agent " << (*it)->getId() << std::endl;
		}
		it++;
	}
}
/*作用：执行一轮游戏
流程：
从上下文中随机选择2个其他代理
与每个选中的代理比较数字大小
记录游戏结果和胜负情况
输出比较结果
游戏规则
每个代理有一个随机数字（0-1之间）
游戏时与其他代理比较数字大小
数字更大的代理获胜,跟踪每个代理的胜负记录和胜率
这是一个典型的基于代理的模拟（Agent-Based Simulation），常用于研究复杂系统中的个体行为和群体动态
*/
