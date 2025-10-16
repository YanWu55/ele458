#include <boost/mpi.hpp>
#include <repast_hpc/RepastProcess.h>

#include "Model.h"


Model::Model(const std::string& propsFile, int argc, char** argv, boost::mpi::communicator* comm) {
	props = new repast::Properties(propsFile, argc, argv, comm);
	stopAt = repast::strToInt(props->getProperty("stop.at"));
	countOfAgents = repast::strToInt(props->getProperty("count.of.agents"));
}


Model::~Model(){
	delete props;
}

void Model::initAgents() {
	int rank = repast::RepastProcess::instance()->rank();
	for(int i = 0; i < countOfAgents; i++) {
		repast::AgentId id(i, rank, 0);
		id.currentRank(rank);
		Agent* agent = new Agent(id);
		context.addAgent(agent);
	}
}


void Model::doSomething() {
	std::vector<Agent*> agents;
	context.selectAgents(countOfAgents, agents); //select all agents


	//each agent picks a random number
	std::vector<Agent*>::iterator it = agents.begin();
	while(it != agents.end()){
		(*it)->pickNumber();
		it++;
	}


	//each agent plays
	it = agents.begin();
	while(it != agents.end()){
		(*it)->play(&context);
		it++;
	}


	//print winning percentages
	it = agents.begin();
	while(it != agents.end()){
		std::cout << "Agent " << (*it)->getId() << ": " << (*it)->getWinningPercentage() << std:: endl;
		it++;
	}
} /*最后一次遍历所有代理,输出每个代理的ID和胜率,显示游戏结果统计.
1.模拟流程总结:这是一个典型的多代理系统模拟循环：
初始化阶段：所有代理选择随机数字
交互阶段：代理之间进行竞争游戏（比较数字大小）
分析阶段：收集并输出每个代理的绩效数据（胜率）
2.代码特点:
使用迭代器：传统的 C++ 迭代器遍历方式
分阶段执行：清晰的三个阶段分离
数据驱动：基于前一个问答中 Agent 类的功能
重复遍历：对同一个代理集合进行三次遍历，每次执行不同操作
这种模式常见于基于代理的建模、游戏模拟和复杂系统研究中，用于观察个体行为如何影响整体系统表现。*/

void Model::initSchedule(repast::ScheduleRunner& runner) {
	runner.scheduleEvent(1, 1, repast::Schedule::FunctorPtr(new repast::MethodFunctor<Model> (this, &Model::doSomething)));
	runner.scheduleStop(stopAt);
}
