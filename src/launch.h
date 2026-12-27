// 旧测试工具读取空布局，以验证额外弹射板已全部退役。
const array<vector<Gap>,circuits> launchPlan{};
const vector<Gap> launchPads{};
const Gap* launchAt(float s){
 float d=localS(s);
 for(const auto& p:launchPads)if(d>=p.start&&d<p.start+p.length)return &p;
 return nullptr;
}
