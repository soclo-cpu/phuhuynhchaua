-module(diem_muoi_game).
-behaviour(gen_server).

-export([
    start_link/0,
    set_quality/1,
    move/2,
    interact/2,
    choose_dialogue/2,
    get_state/1
]).

-export([
    init/1,
    handle_call/3,
    handle_cast/2,
    handle_info/2,
    terminate/2,
    code_change/3
]).

-record(npc, {
    id,
    name,
    pos,        %% {X, Y, Z}
    lines = []
}).

-record(state, {
    quality = high,     %% high | low (tuong duong LOW trong HTML)
    player_pos = {0.0, 0.8, 16.0},
    yaw = 0.0,
    quest = <<"Di chuyen, lam bai thi 4 mon lop 12 va tim nguoi tro chuyen.">>,
    rooms = [
        {class_12a1, <<"LỚP 12A1">>, {0.0, 1.7, -20.0}},
        {parents_room, <<"Bố mẹ">>, {-6.0, 1.5, 25.0}},
        {child_room, <<"Phòng con">>, {-6.0, 1.5, 31.0}},
        {study_room, <<"Phòng học">>, {-6.0, 1.5, 37.0}},
        {dining_room, <<"Phòng ăn">>, {6.0, 1.5, 25.0}},
        {kitchen, <<"Bếp">>, {6.0, 1.5, 31.0}},
        {bathroom, <<"Phòng tắm">>, {6.0, 1.5, 37.0}}
    ],
    walls = [
        %% {MinX, MaxX, MinZ, MaxZ}
        {-8.3, -7.7, -26.3, -13.7},
        {7.7, 8.3, -26.3, -13.7},
        {-10.3, -9.7, 14.0, 40.0},
        {9.7, 10.3, 14.0, 40.0}
    ],
    npcs = [],
    active_dialogue = undefined,
    exam_done = false,
    ending = undefined
}).

%% API
start_link() ->
    gen_server:start_link({local, ?MODULE}, ?MODULE, [], []).

set_quality(Quality) when Quality =:= low; Quality =:= high ->
    gen_server:call(?MODULE, {set_quality, Quality}).

move(Dir, Speed) ->
    gen_server:call(?MODULE, {move, Dir, Speed}).

interact(Key, ChoiceIdx) when Key =:= e; Key =:= c ->
    gen_server:call(?MODULE, {interact, Key, ChoiceIdx}).

choose_dialogue(NpcId, OptionIdx) ->
    gen_server:call(?MODULE, {choose_dialogue, NpcId, OptionIdx}).

get_state(Pid) ->
    gen_server:call(Pid, get_state).

%% gen_server callbacks
init([]) ->
    Npcs = [
        #npc{id = ban, name = <<"Bạn">>, pos = {0.0, 0.8, 16.0},
             lines = [<<"Áp lực kỳ thi đang đè nặng.">>]},
        #npc{id = ban_than, name = <<"Bạn thân">>, pos = {-3.0, 0.8, -16.0},
             lines = [<<"Cậu vẫn ổn chứ? Đừng tự ép mình quá.">>]},
        #npc{id = bo, name = <<"Bố">>, pos = {-1.15, 0.8, 20.6},
             lines = [<<"Bố kỳ vọng nhiều vào kết quả lần này.">>]},
        #npc{id = me, name = <<"Mẹ">>, pos = {1.15, 0.8, 20.6},
             lines = [<<"Nhớ ăn uống và nghỉ ngơi, đừng thức khuya nữa.">>]}
    ],
    {ok, #state{npcs = Npcs}}.

handle_call({set_quality, Quality}, _From, State) ->
    {reply, ok, State#state{quality = Quality}};

handle_call({move, Dir, Speed}, _From, #state{player_pos = {X, Y, Z}, walls = Walls} = State) ->
    {Dx, Dz} = dir_vector(Dir),
    NX = X + Dx * Speed,
    NZ = Z + Dz * Speed,
    NewPos = case collides({NX, NZ}, Walls) of
        true  -> {X, Y, Z};
        false -> {NX, Y, NZ}
    end,
    {reply, {ok, NewPos}, State#state{player_pos = NewPos}};

handle_call({interact, e, _}, _From, #state{player_pos = Pos, npcs = Npcs} = State) ->
    case find_nearest_npc(Pos, Npcs, 3.0) of
        none ->
            {reply, {ok, no_target}, State};
        #npc{id = Id, name = Name, lines = Lines} ->
            Dialogue = #{
                npc => Id,
                name => Name,
                lines => Lines,
                options => [
                    {1, <<"Kể về áp lực 4 môn">>},
                    {2, <<"Nhờ giúp đỡ">>},
                    {3, <<"Im lặng rời đi">>}
                ]
            },
            {reply, {ok, Dialogue}, State#state{active_dialogue = Dialogue}}
    end;

handle_call({interact, c, _}, _From, State) ->
    {reply, {ok, cleared}, State#state{active_dialogue = undefined}};

handle_call({choose_dialogue, _NpcId, 3}, _From, State) ->
    {reply, {ok, closed}, State#state{active_dialogue = undefined}};

handle_call({choose_dialogue, NpcId, Option}, _From, State) ->
    NextQuest = case {NpcId, Option} of
        {ban_than, 2} -> <<"Đã tìm được người chia sẻ. Quay lại phòng thi hoặc về nhà.">>;
        {_, 1}        -> <<"Ôn tập 4 môn lớp 12 và giữ bình tĩnh.">>;
        _             -> State#state.quest
    end,
    {reply, {ok, NextQuest}, State#state{quest = NextQuest, active_dialogue = undefined}};

handle_call(get_state, _From, State) ->
    {reply, {ok, State}, State}.

handle_cast(_Msg, State) ->
    {noreply, State}.

handle_info(_Info, State) ->
    {noreply, State}.

terminate(_Reason, _State) ->
    ok.

code_change(_OldVsn, State, _Extra) ->
    {ok, State}.

%% Helpers
dir_vector(w) -> {0.0, -1.0};
dir_vector(s) -> {0.0, 1.0};
dir_vector(a) -> {-1.0, 0.0};
dir_vector(d) -> {1.0, 0.0};
dir_vector(_) -> {0.0, 0.0}.

collides({X, Z}, Walls) ->
    lists:any(fun({MinX, MaxX, MinZ, MaxZ}) ->
        (X >= MinX) andalso (X =< MaxX) andalso (Z >= MinZ) andalso (Z =< MaxZ)
    end, Walls).

find_nearest_npc(Pos, Npcs, MaxDist) ->
    WithDist = [
        {dist(Pos, N#npc.pos), N} || N <- Npcs, dist(Pos, N#npc.pos) =< MaxDist
    ],
    case lists:keysort(1, WithDist) of
        [{_, Nearest} | _] -> Nearest;
        [] -> none
    end.

dist({X1, Y1, Z1}, {X2, Y2, Z2}) ->
    math:sqrt((X1 - X2)*(X1 - X2) + (Y1 - Y2)*(Y1 - Y2) + (Z1 - Z2)*(Z1 - Z2)).
