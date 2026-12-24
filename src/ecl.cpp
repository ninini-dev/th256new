#include <iostream>
#include <ostream>
#include <own/ecl.h>
std::vector<ECL> ecl_commands;
uint32_t currentEcl=0;
uint32_t eclTime=0;

struct EclEvent {
    ECL* cmd;
    uint32_t t;
    uint32_t count;
};
std::vector<EclEvent> ecl_query;
void ECLLoad() {
    eclTime=0;
    currentEcl=0;
    ecl_query.clear();
}
#include <own/random.h>
void ECLLoop() {
    ECL* c;
    while (currentEcl < ecl_commands.size()) {

        c = &ecl_commands[currentEcl];

        if (c->time > eclTime)
            break;

        EclEvent e;
        e.count = 0;
        e.t = 0;
        e.cmd = c;

        ecl_query.push_back(e);
        currentEcl++;
    } 

    for (uint32_t i=0; i<ecl_query.size(); ) {
        EclEvent& e = ecl_query[i];
        if (e.t>=e.cmd->delay) {
            glm::vec2 pos;
            if(e.cmd->spawn.size()>0) {
                if(!e.cmd->spawnMode)
                    pos=e.cmd->spawn[e.count%e.cmd->spawn.size()];
                else
                    pos=e.cmd->spawn[getRandomSize(e.cmd->spawn.size())];

                new_enemy(pos.x,pos.y,e.cmd->enemy,e.cmd->paths,e.count);
            }
            e.t=0;
            e.count++;
            if(e.count==e.cmd->amount) {
                e=ecl_query.back();
                ecl_query.pop_back();
                continue;
            }
            if (e.cmd->delay == 0)
                continue;
            //remove e
        }else
            e.t++;

        i++;
    }
    eclTime++;
}