// DIEM MUOI - ban chuyen doi C++ / raylib tu game HTML goc
// Build (Windows, raylib da cai): g++ diem_muoi_raylib.cpp -o DiemMuoi.exe -std=c++17 -O2 -lraylib -lopengl32 -lgdi32 -lwinmm
// Dat font ho tro tieng Viet tai resources/DejaVuSans.ttf (hoac sua FONT_PATH).
#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <sstream>
#include <random>

static const char* FONT_PATH = "resources/DejaVuSans.ttf";
static constexpr int SW=1280, SH=720;
struct Actor { std::string name; Vector3 pos; Color color; float radius=0.48f; bool visible=true; };
struct Choice { std::string label; int action=0; };
struct Question { std::string subject, prompt; std::array<std::string,4> answers; int correct=0; };
struct Event { std::string title, description, a, resultA, b, resultB; Vector3 pos; };

static Font font; static bool customFont=false;
static Color C(const char* hex) { (void)hex; return WHITE; }
static void Txt(const std::string& s,int x,int y,float size,Color c=RAYWHITE){ if(customFont) DrawTextEx(font,s.c_str(),{(float)x,(float)y},size,1,c); else DrawText(s.c_str(),x,y,(int)size,c); }
static void Center(const std::string& s,int y,float size,Color c=RAYWHITE){int w=customFont?(int)MeasureTextEx(font,s.c_str(),size,1).x:MeasureText(s.c_str(),(int)size);Txt(s,(SW-w)/2,y,size,c);}
static void BoxText(const std::string& s, Rectangle r, float size, Color c=RAYWHITE){
    DrawRectangleRounded(r,0.08f,8,{12,18,30,235}); DrawRectangleRoundedLines(r,0.08f,8,{110,128,154,255});
    std::istringstream in(s); std::string word,line; int y=(int)r.y+16; float maxw=r.width-30;
    while(in>>word){std::string test=line.empty()?word:line+" "+word; float w=customFont?MeasureTextEx(font,test.c_str(),size,1).x:(float)MeasureText(test.c_str(),(int)size); if(w>maxw&&!line.empty()){Txt(line,(int)r.x+15,y,size,c);y+=(int)(size+8);line=word;}else line=test;}
    if(!line.empty())Txt(line,(int)r.x+15,y,size,c);
}
static std::vector<Event> MakeEvents(){return {
 {"Con mưa bất chợt (cổng trường)","Mưa đổ xuống khi tan học. Một bạn cùng lớp chìa ô ra.","Đi chung ô","Lần đầu trong ngày có người hỏi bạn ăn gì chưa.","Đội mưa về","Bạn lặng lẽ đi về dưới cơn mưa.",{0,0,-11}},
 {"Con mèo ướt (gốc cây)","Một con mèo con run dưới gốc cây.","Che cho nó","Nó dụi vào tay bạn. Bạn thấy lòng ấm lên.","Đi tiếp","Tiếng kêu nhỏ dần phía sau.",{-4,0,-5}},
 {"Bảng danh dự","Tên bạn đứng thứ hai. Bạn đã sợ con số này cả tuần.","Kể với bạn nỗi sợ đó","Bạn ấy nói: hạng nhì vẫn là rất nỗ lực.","Giấu đi","Bạn quay mặt khỏi tấm bảng.",{3,0,-12}},
 {"Tấm ảnh cũ (phòng học ở nhà)","Ảnh mẹ thời cấp 3, đứng sau Tiến Phát trên bục nhận thưởng.","Hiểu rằng đó là vết thương của mẹ","Hiểu không có nghĩa là bạn đáng bị đau.","Úp ảnh xuống","Cái tên ấy vẫn ám cả căn nhà.",{-4,0,36}},
 {"Buổi tập văn nghệ (sân cờ)","Lớp đang tập hát và thiếu một người.","Đứng vào hàng","Bạn hát nhỏ, nhưng bạn đã hát.","Đứng nhìn","Tiếng hát ở rất gần mà như rất xa.",{-4,0,-9}},
 {"Tờ giấy phòng tư vấn (hành lang)","Tờ giấy ghi giờ mở cửa phòng tư vấn và số 111.","Chép số vào tay","Ba chữ số, dễ nhớ.","Bỏ qua","Tờ giấy bay phần phật trong gió.",{-2,0,-13}},
 {"Món quà chia tay (sân trường)","Bạn thân để lại một cuốn sổ và địa chỉ liên lạc.","Viết trang đầu tiên","Hôm nay tớ buồn. Viết ra được là một bước.","Cất vào cặp","Cuốn sổ nặng hơn bạn tưởng.",{-3,0,-8}},
 {"Ghế đá trống (đường về)","Chỗ hai đứa từng ngồi. Hôm nay chỉ còn lá.","Nhắn tin cho bạn ấy","Bên kia trả lời: Tớ đây.","Ngồi một mình","Trời tối lúc nào không hay.",{3,0,-4}},
 {"Bức vẽ hồi nhỏ (phòng khách)","Bức vẽ ngày bé: bạn muốn làm người trồng cây.","Giữ lại ước mơ","Bạn vẫn là người có điều mình thích.","Gấp lại","Đã lâu không ai hỏi bạn thích gì.",{-4,0,16}},
 {"Cuộc gọi từ Hàn Quốc (trên đường)","Điện thoại rung. Là bạn thân.","Bắt máy và nói thật","Cậu hứa nói với cô nhé. Tớ ở đây.","Để chuông reo","Tin nhắn đến: Lúc nào gọi lại cũng được.",{0,0,4}}
};}
static std::vector<std::string> goals={"Nói chuyện với Mẹ","Đến trường gặp bạn thân","Vào lớp, ngồi vào chỗ có vòng sáng chờ đề","Về nhà đưa điểm cho Bố","Vào phòng, ngồi vào bàn học","Sự kiện"};
static std::vector<std::string> dayLines={
 "Đầu năm mà dưới 10 thì liệu hồn.","Hôm qua chưa đủ cố. Hôm nay đừng để tao thất vọng.","Con nhà người ta không bao giờ cãi.","Thằng Tiến Phát hồi xưa chưa bao giờ để mẹ đứng nhất.","Thi đủ 4 môn đúng không? Không được thiếu điểm nào.","Tiến Phát 25 tuổi đã là thạc sĩ. Học đến 3 giờ sáng cho tao.","Nó 28 tuổi là tiến sĩ. Còn mày thì sao?","Bạn bè gì nữa, lo mà học.","Còn hai ngày nữa là tổng kết. Liệu mà làm.","Kiểm tra cuối đợt. Mười điểm, không hơn không kém."};
static std::vector<std::string> friendLines={"Cậu trông mệt thế. Tối qua ngủ được không?","Ăn chung hộp xôi với tớ nhé?","Tay cậu run kìa. Ở nhà có chuyện gì?","Cậu cứ nhắc Tiến Phát. Đó là ai?","Cuối tuần sang nhà tớ học không?","Cô chủ nhiệm hỏi thăm cậu đấy.","Tớ có chuyện buồn: nhà tớ sắp sang Hàn Quốc."};
static std::vector<std::string> teacherLines={"Cô thấy mấy hôm nay em im lặng quá.","Phòng tư vấn của trường luôn mở cho em.","Dù điểm thế nào, giá trị của em không nằm ở đó."};
static std::vector<Question> BuildQuestions(int day){
 std::vector<Question> q; auto add=[&](std::string s,std::string p,std::array<std::string,4>a,int c=0){q.push_back({s,p,a,c});};
 const int a=2+rand()%5,b=2+rand()%4,n=2+rand()%4;
 std::vector<Question> math={
 {"Toán","Một cửa hàng giảm 20% cho chiếc áo giá 200 nghìn đồng. Giá mới?",{"160 nghìn","180 nghìn","40 nghìn","220 nghìn"},0},
 {"Toán","Nguyên hàm của 4x là?",{"2x² + C","4x² + C","4 + C","2x + C"},0},
 {"Toán","Đạo hàm của y = e^(3x) là?",{"3e^(3x)","e^(3x)","e^(3x)/3","3x·e^(3x)"},0},
 {"Toán","Giá trị log cơ số 2 của 2^4 là?",{"4","5","3","8"},0},
 {"Toán","Bán kính mặt cầu x²+y²+z² = 25 là?",{"5","25","10","2.5"},0}};
 std::vector<Question> physics={
 {"Vật lý","Xe chạy đều 20 m/s trong 30 s. Quãng đường là?",{"600 m","60 m","50 m","900 m"},0},
 {"Vật lý","20 °C bằng bao nhiêu Kelvin (xấp xỉ)?",{"293 K","253 K","20 K","373 K"},0},
 {"Vật lý","Đơn vị cảm ứng từ là gì?",{"tesla","weber","henry","volt"},0},
 {"Vật lý","Tia alpha là dòng hạt nhân nào?",{"helium","hydrogen","lithium","deuterium"},0},
 {"Vật lý","Khí bị nén đẳng nhiệt còn nửa thể tích. Áp suất sẽ?",{"tăng gấp đôi","giảm một nửa","không đổi","tăng gấp bốn"},0}};
 std::vector<Question> chem={
 {"Hóa học","Đặc điểm của cao su lưu hóa so với cao su thiên nhiên?",{"đàn hồi và bền hơn","tan tốt hơn trong xăng","kém bền nhiệt hơn","mất tính đàn hồi"},0},
 {"Hóa học","Dung dịch protein gặp Cu(OH)₂ trong kiềm có màu gì?",{"tím","xanh lục","vàng","đỏ gạch"},0},
 {"Hóa học","Công thức của glucose là?",{"C₆H₁₂O₆","C₁₂H₂₂O₁₁","C₂H₅OH","(C₆H₁₀O₅)ₙ"},0},
 {"Hóa học","Kim loại dẫn điện tốt nhất?",{"Ag","Cu","Au","Al"},0},
 {"Hóa học","Polyethylene được trùng hợp từ chất nào?",{"ethylene","propylene","styrene","vinyl chloride"},0}};
 std::vector<Question> english={
 {"Tiếng Anh","Plastic waste is one of the ___ problems facing coastal cities.",{"most serious","more serious","seriously","seriousness"},0},
 {"Tiếng Anh","The club aims to raise public ___ of mental health.",{"awareness","aware","awarely","unaware"},0},
 {"Tiếng Anh","Students are encouraged to ___ part in community projects.",{"take","do","make","get"},0},
 {"Tiếng Anh","If I ___ you, I would take a rest.",{"were","am","will be","have been"},0},
 {"Tiếng Anh","She has lived here ___ 2010.",{"since","for","in","from"},0}};
 auto pick=[&](std::vector<Question> v){std::shuffle(v.begin(),v.end(),std::mt19937(rand()));for(int i=0;i<10;i++)q.push_back(v[i%v.size()]);};
 if(day%5==0||day==1){pick(math);pick(physics);pick(chem);pick(english);}else {int k=(day-1)%4;pick(k==0?math:k==1?physics:k==2?chem:english);} return q;
}

enum Mode{INTRO,PLAY,DIALOGUE,EXAM,ENDING};
int main(){SetConfigFlags(FLAG_MSAA_4X_HINT|FLAG_WINDOW_RESIZABLE);InitWindow(SW,SH,"Diem Muoi - C++ raylib");SetTargetFPS(60);srand((unsigned)time(nullptr));
 if(FileExists(FONT_PATH)){font=LoadFontEx(FONT_PATH,32,nullptr,0);customFont=true;} else font=GetFontDefault();
 Camera3D cam={0};cam.position={0,2.0f,5.0f};cam.target={0,1,-5};cam.up={0,1,0};cam.fovy=70;cam.projection=CAMERA_PERSPECTIVE;
 Mode mode=INTRO;int day=1,stage=0,got=0,trust=0,qIndex=0,examScore=0;bool third=false,seated=false,goodEnd=false;float yaw=0,pitch=0,elapsed=0;
 Vector3 player={0,0,16};std::vector<Event> events=MakeEvents();std::vector<Question> exam;std::vector<int> scores(4,0);int currentSubject=0;
 Actor mom{"Mẹ",{-5,0,19},{190,130,145,255}},dad{"Bố",{5,0,20},{95,105,125,255}},friendA{"Bạn thân",{0,0,-8},{90,155,205,255}},teacher{"Cô giáo",{0,0,-24},{185,155,105,255}},chair{"Chỗ ngồi",{2,0,-18},{180,165,115,255}},desk{"Bàn học",{-7,0,39},{125,90,60,255}};
 std::vector<Actor> cranes={{"Hạc giấy",{-7,0,-25},{235,220,190,255}},{"Hạc giấy",{7,0,6},{235,220,190,255}},{"Hạc giấy",{-6,0,-5},{235,220,190,255}}};
 std::string dialogue,questionTitle;std::vector<Choice> choices;int selected=0;bool lowScore=false;std::string eventResult;
 auto say=[&](std::string s,std::vector<Choice> c){dialogue=s;choices=std::move(c);selected=0;mode=DIALOGUE;};
 auto startExam=[&](){exam=BuildQuestions(day);qIndex=0;examScore=0;scores.assign(4,0);mode=EXAM;};
 auto startEvent=[&](){auto&e=events[day-1];say(e.title+"\n\n"+e.description,{{e.a,11},{e.b,12}});};
 auto beginDay=[&](){stage=0;player={0,0,16};mom.visible=true;friendA.visible=day<=7;teacher.visible=day>7;dad.visible=true;};
 auto finishExam=[&](){stage=5;lowScore=examScore<10;say("BẢNG ĐIỂM\n\nBạn đã hoàn thành bài thi. Điểm số không quyết định giá trị của bạn.\n\nBạn phải mang kết quả về cho bố mẹ.",{{"Tiếp tục",0}});};
 auto advanceQuestion=[&](){qIndex++;if(qIndex>= (int)exam.size())finishExam();};
 auto interact=[&](){if(mode!=PLAY)return;Actor* near=nullptr;float best=2.7f;auto test=[&](Actor& a){if(!a.visible)return;float d=Vector2Distance({player.x,player.z},{a.pos.x,a.pos.z});if(d<best){best=d;near=&a;}};test(mom);test(dad);test(friendA);test(teacher);test(chair);test(desk);for(auto&c:cranes)test(c);
 if(stage==5){Event&e=events[day-1];float d=Vector2Distance({player.x,player.z},{e.pos.x,e.pos.z});if(d<best){startEvent();return;}}
 if(!near)return;
 if(near->name=="Hạc giấy"){near->visible=false;got++;say(got==1?"\"Cậu đã cố gắng nhiều rồi.\"":got==2?"\"Điểm số không đo được cậu.\"":"\"Lúc khó quá, hãy nói với người lớn cậu tin.\"",{{"Tiếp tục",0}});return;}
 if(stage==0&&near==&mom){say("Mẹ: "+dayLines[day-1],{{"Dạ.",8},{"Con mệt quá mẹ ơi.",9}});return;}
 if(stage==1&&day<=7&&near==&friendA){say("Bạn thân: "+friendLines[(day-1)%friendLines.size()]+"\n\nCậu không đáng bị đối xử tệ. Mình có thể nói với cô giáo nhé.",{{"Cảm ơn cậu. Tớ muốn nói thật.",1},{"Không có gì đâu.",2}});return;}
 if(stage==1&&day>7&&near==&teacher){say("Cô giáo: "+teacherLines[(day-8)%teacherLines.size()]+"\n\nEm không phải tự chịu một mình.",{{"Em đang rất khó khăn ở nhà ạ.",1},{"Em chưa sẵn sàng nói.",2}});return;}
 if(stage==2&&near==&chair){say("Bạn ngồi vào chỗ. Cô giáo đặt đề thi lên bàn.",{{"Nhận đề và bắt đầu làm bài",3}});return;}
 if(stage==3&&(near==&dad||near==&mom)){say("Bố mẹ nhìn bảng điểm. Không khí trong nhà trở nên căng thẳng.\n\nNếu bạn cảm thấy không an toàn, hãy tìm một người lớn đáng tin cậy hoặc gọi 111.",{{"Đi vào phòng",4}});return;}
 if(stage==4&&near==&desk){say("Đêm ngày thứ "+std::to_string(day)+" khép lại. Bạn đã cố gắng rất nhiều hôm nay.",{{"Sang ngày mới",5}});return;}
 say(near->name+": Hãy đi theo mục tiêu hôm nay nhé.",{{"Tiếp tục",0}});
 };
 while(!WindowShouldClose()){
  float dt=GetFrameTime();elapsed+=dt;int mx=GetMouseX(),my=GetMouseY();
  if(mode==PLAY){Vector3 forward={sinf(yaw),0,-cosf(yaw)},right={cosf(yaw),0,sinf(yaw)};Vector3 move={0};if(IsKeyDown(KEY_W))move=Vector3Add(move,forward);if(IsKeyDown(KEY_S))move=Vector3Subtract(move,forward);if(IsKeyDown(KEY_D))move=Vector3Add(move,right);if(IsKeyDown(KEY_A))move=Vector3Subtract(move,right);if(Vector3Length(move)>0){move=Vector3Scale(Vector3Normalize(move),4*dt);player=Vector3Add(player,move);}if(IsKeyPressed(KEY_C))third=!third;if(IsKeyPressed(KEY_E))interact();if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT)){yaw+=GetMouseDelta().x*.003f;pitch=Clamp(pitch-GetMouseDelta().y*.002f,-.7f,.7f);}if(IsKeyPressed(KEY_ONE))interact();
   if(stage==2&&Vector2Distance({player.x,player.z},{2,-18})<3.0f){} }
  if(mode==DIALOGUE){if(IsKeyPressed(KEY_DOWN))selected=(selected+1)%choices.size();if(IsKeyPressed(KEY_UP))selected=(selected+(int)choices.size()-1)%choices.size();if(IsKeyPressed(KEY_ENTER)||IsKeyPressed(KEY_SPACE)||IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){int idx=selected;if(my>SH-210&&my<SH-60){int row=(my-(SH-200))/42;if(row>=0&&row<(int)choices.size())idx=row;}int action=choices[idx].action;choices.clear();mode=PLAY;
    if(action==8||action==9){stage=1;}else if(action==1){trust++;if(stage==1)stage=2;}else if(action==2){if(stage==1)stage=2;}else if(action==3){startExam();}else if(action==4){stage=4;}else if(action==5){if(day<10){day++;beginDay();}else{say("Đêm ngày thứ 10. Căn phòng rất tĩnh. Điện thoại ở ngay cạnh tay bạn.\n\nBạn có thể tìm sự giúp đỡ từ người lớn đáng tin cậy.",{{"Gọi 111 hoặc nhắn cho cô giáo",6},{"Tự giữ mọi chuyện trong lòng",7}});}}else if(action==6){goodEnd=true;mode=ENDING;}else if(action==7){goodEnd=false;mode=ENDING;}else if(action==11){trust++;eventResult=events[day-1].resultA;say(eventResult,{{"Về nhà",13}});}else if(action==12){eventResult=events[day-1].resultB;say(eventResult,{{"Về nhà",13}});}else if(action==13){stage=3;}
   }}
  if(mode==EXAM&&qIndex<(int)exam.size()){int answer=-1;for(int k=0;k<4;k++)if(IsKeyPressed((KeyboardKey)(KEY_ONE+k)))answer=k;if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){int y0=SH-300;int row=(my-y0)/55;if(row>=0&&row<4)answer=row;}if(answer>=0){if(answer==exam[qIndex].correct)examScore++;advanceQuestion();}}
  if(mode==ENDING&&IsKeyPressed(KEY_ENTER)){day=1;got=trust=0;beginDay();mode=INTRO;}
  // Camera and 3D scene
  Vector3 target={player.x,1.1f,player.z};if(third){Vector3 back={sinf(yaw)*4,2.6f,-cosf(yaw)*4};cam.position=Vector3Add(player,back);}else{cam.position={player.x+cosf(yaw)*.08f,player.y+1.55f,player.z+sinf(yaw)*.08f};target=Vector3Add(cam.position,{sinf(yaw)*10,sinf(pitch)*5,-cosf(yaw)*10});}cam.target=target;
  BeginDrawing();ClearBackground({75,87,108,255});BeginMode3D(cam);
  DrawPlane({0,-.06f,0},{100,100},{71,79,68,255});
  // School corridor and classroom, simplified geometry of original scene
  DrawCube({0,.02f,-4},{4,.08f,30},{105,103,96,255});DrawCube({0,.02f,-20},{16,.08f,12},{109,106,99,255});DrawCube({0,1.7f,-26},{16,3.4f,.3f},{181,173,142,255});DrawCube({-8,1.7f,-20},{.3f,3.4f,12},{181,173,142,255});DrawCube({8,1.7f,-20},{.3f,3.4f,12},{181,173,142,255});
  DrawCube({0,.02f,18},{20,.08f,8},{185,165,140,255});DrawCube({0,.02f,31},{4,.08f,18},{140,111,88,255});for(int x:{-10,10})DrawCube({(float)x,1.5f,27},{.3f,3,26},{217,203,170,255});DrawCube({0,1.5f,40},{20,3,.3f},{217,203,170,255});
  // desks, room props, benches, trees
  for(int z=-22;z<-10;z+=3)for(int x:{-5,-2,2,5}){DrawCube({(float)x,.48f,(float)z},{1.1f,.12f,.65f},{112,79,49,255});DrawCube({(float)x,.23f,(float)z},{.08f,.46f,.08f},{55,48,42,255});}
  for(int i=0;i<14;i++){float x=(i%2?1:-1)*(6+i%3),z=-11+i*1.6f;DrawCube({x,1,z},{.4f,2,.4f},{75,58,44,255});DrawSphere({x,2.8f,z},1.0f,{53,72,56,255});}
  auto actorDraw=[&](Actor&a){if(!a.visible)return;DrawCylinder({a.pos.x,.65f,a.pos.z},.3f,.3f,1.3f,12,a.color);DrawSphere({a.pos.x,1.55f,a.pos.z},.28f,{218,184,154,255});};actorDraw(mom);actorDraw(dad);actorDraw(friendA);actorDraw(teacher);actorDraw(chair);actorDraw(desk);for(auto&c:cranes)actorDraw(c);
  if(stage==5){auto&e=events[day-1];DrawCube({e.pos.x,.5f,e.pos.z},{.8f,1,.5f},{207,179,118,255});DrawSphere({e.pos.x,1.2f,e.pos.z},.3f,{240,220,170,255});}
  DrawCube({player.x,.8f,player.z},{.55f,1.5f,.4f},{72,112,165,255});DrawSphere({player.x,1.65f,player.z},.25f,{225,190,160,255});
  EndMode3D();
  // HUD
  DrawRectangle(12,12,500,70,{10,16,28,210});Txt("DIEM MUOI  |  Ngay "+std::to_string(day)+"/10",26,20,24,RAYWHITE);std::string goal=stage==5?"Su kien: "+events[day-1].title:goals[std::min(stage,5)];Txt(goal,26,51,18,{235,220,175,255});Txt("Hac giay: "+std::to_string(got)+"/3",SW-180,22,20,RAYWHITE);
  DrawRectangle(12,SH-48,420,36,{10,16,28,190});Txt("WASD: di chuyen | Chuot: nhin | E: tuong tac | C: doi goc nhin",22,SH-41,16,RAYWHITE);
  if(mode==INTRO){DrawRectangle(0,0,SW,SH,{5,8,15,190});Center("DIEM MUOI",120,52,{245,225,180,255});Center("Cau chuyen 10 ngay cua mot hoc sinh lop 12",190,24,RAYWHITE);BoxText("Ban vao vai mot hoc sinh chiu ap luc diem so. Hay den truong, tro chuyen voi moi nguoi, lam bai thi va tim nguoi co the giup do.\n\nWASD di chuyen, chuot de xoay nhin, E tuong tac, C doi goc nhin. Trong hoi thoai, dung mui ten va Enter.", {220,260,840,190},22);Center("NHAN ENTER DE BAT DAU",510,24,{255,220,140,255});if(IsKeyPressed(KEY_ENTER)){mode=PLAY;beginDay();}}
  if(mode==DIALOGUE){DrawRectangle(0,0,SW,SH,{0,0,0,80});BoxText(dialogue,{80,SH-300,SW-160,145},22);for(int i=0;i<(int)choices.size();i++){Rectangle r={80.0f,SH-140+i*42.0f,SW-160.0f,36};DrawRectangleRounded(r,.12f,6,i==selected?Color{68,91,125,255}:Color{35,48,68,245});Txt(std::to_string(i+1)+". "+choices[i].label,98,(int)r.y+7,19,RAYWHITE);}}
  if(mode==EXAM){DrawRectangle(0,0,SW,SH,{5,9,18,220});if(qIndex<(int)exam.size()){Question&q=exam[qIndex];Center(q.subject+" - Cau "+std::to_string(qIndex+1)+"/"+std::to_string(exam.size()),120,28,{255,220,150,255});BoxText(q.prompt,{150,190,980,110},26);for(int i=0;i<4;i++){Rectangle r={180,SH-300+i*55.0f,920,44};DrawRectangleRounded(r,.1f,6,{38,53,76,255});Txt(std::to_string(i+1)+". "+q.answers[i],200,(int)r.y+9,21,RAYWHITE);}Center("Chon dap an bang chuot hoac phim 1-4",SH-55,17,{200,210,225,255});}}
  if(mode==ENDING){DrawRectangle(0,0,SW,SH,{5,8,15,235});Center(goodEnd?"GOOD ENDING: BINH MINH":"ENDING: CAN MOT NGUOI LANG NGHE",150,36,{245,220,175,255});BoxText(goodEnd?"Ban da tim den nguoi lon dang tin. Nguoi lon vao cuoc de ban duoc an toan. Con duong con dai, nhung ban khong di mot minh.\n\nNeu ban hoac mot nguoi ban biet dang gap nguy hiem, hay tim nguoi lon dang tin va goi 111 de duoc ho tro.":"Ban da giu nhieu dieu trong long. Cau chuyen chua dong lai: van co nguoi san sang lang nghe. Hay thu tim mot nguoi lon dang tin va noi voi ho dieu dang xay ra.\n\nTong dai bao ve tre em: 111.",{180,260,920,210},24);Center("ENTER de choi lai",540,22,{255,220,150,255});}
  EndDrawing();
 }
 if(customFont)UnloadFont(font);CloseWindow();return 0;
}
