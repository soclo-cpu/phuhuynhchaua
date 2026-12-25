# ĐIỂM MƯỜI - BẢN TRUYỆN CHỮ
# Chuyển thể từ nội dung cốt truyện HTML gốc.
# Không dùng HTML, JavaScript, hình ảnh, âm thanh hay thư viện ngoài.

from textwrap import fill

TRANG = "=" * 68
trust = 0
scores = {"Toán": 10, "Vật lý": 10, "Hóa học": 10, "Tiếng Anh": 10}

DAYS = [
    {
        "mother": "Đầu năm mà dưới 10 thì liệu hồn.",
        "friend": ("Cậu trông mệt thế. Tối qua ngủ được không?", "Không, tớ sợ kiểm tra.", "Cảm ơn cậu đã nói thật."),
        "father": "Hôm qua chưa đủ cố. Hôm nay đừng để tao thất vọng.",
        "event": ("Cơn mưa bất chợt (cổng trường)", "Mưa đổ xuống khi tan học. Một bạn cùng lớp chìa ô ra.", "Đi chung ô", "Lần đầu trong ngày có người hỏi bạn ăn gì chưa.", "Đội mưa về", "Áo ướt sũng suốt quãng đường."),
    },
    {
        "mother": "Hôm qua chưa đủ cố. Hôm nay đừng để tao thất vọng.",
        "friend": ("Ăn chung hộp xôi với tớ nhé?", "Ừ, ở cạnh cậu tớ thấy đỡ hơn.", "Vậy mai tớ mang hai hộp."),
        "father": "Con nhà người ta không bao giờ cãi.",
        "event": ("Con mèo ướt (gốc cây)", "Một con mèo con run dưới gốc cây.", "Che cho nó", "Nó dụi vào tay bạn. Bạn thấy lòng ấm lên.", "Đi tiếp", "Tiếng kêu nhỏ dần phía sau."),
    },
    {
        "mother": "Con nhà người ta không bao giờ cãi.",
        "friend": ("Tay cậu run kìa. Ở nhà có chuyện gì?", "Bố mẹ đánh mắng tớ vì điểm.", "Cậu không đáng bị như vậy. Mình nói với cô nhé."),
        "father": "Thằng Tiến Phát hồi xưa chưa bao giờ để mẹ đứng nhất.",
        "event": ("Bảng danh dự", "Tên bạn đứng thứ hai. Bạn đã sợ con số này cả tuần.", "Kể với bạn nỗi sợ đó", "Bạn ấy nói: hạng nhì vẫn là rất nỗ lực.", "Giấu đi", "Bạn quay mặt khỏi tấm bảng."),
    },
    {
        "mother": "Con nhà người ta có ai để mẹ phải nhắc đâu.",
        "friend": ("Cậu cứ nhắc Tiến Phát. Đó là ai?", "Một cái bóng mà tớ phải chạy theo.", "Đó là chuyện của bố mẹ, không phải lỗi của cậu."),
        "father": "Thi đủ 4 môn đúng không? Không được thiếu điểm nào.",
        "event": ("Tấm ảnh cũ (phòng học ở nhà)", "Ảnh mẹ thời cấp 3, đứng sau Tiến Phát trên bục nhận thưởng.", "Hiểu rằng đó là vết thương của mẹ", "Hiểu không có nghĩa là bạn đáng bị đau.", "Úp ảnh xuống", "Cái tên ấy vẫn ám cả căn nhà."),
    },
    {
        "mother": "Tao thức khuya dậy sớm không phải để nhìn điểm chín.",
        "friend": ("Cuối tuần sang nhà tớ học không?", "Tớ muốn, vì tớ ngại về nhà.", "Mẹ tớ cũng muốn gặp cậu. Cậu được chào đón."),
        "father": "Tiến Phát 25 tuổi đã là thạc sĩ. Học đến 3 giờ sáng cho tao.",
        "event": ("Buổi tập văn nghệ (sân cờ)", "Lớp đang tập hát và thiếu một người.", "Đứng vào hàng", "Bạn hát nhỏ, nhưng bạn đã hát.", "Đứng nhìn", "Tiếng hát ở rất gần mà như rất xa."),
    },
    {
        "mother": "Đừng có mà trưng cái mặt đó ra.",
        "friend": ("Cô chủ nhiệm hỏi thăm cậu đấy.", "Có lẽ tớ sẽ nói với cô.", "Tớ sẽ đi cùng cậu."),
        "father": "Nó 28 tuổi là tiến sĩ. Còn mày thì sao?",
        "event": ("Tờ giấy phòng tư vấn (hành lang)", "Tờ giấy ghi giờ mở cửa phòng tư vấn và số 111.", "Chép số vào tay", "Ba chữ số, dễ nhớ.", "Bỏ qua", "Tờ giấy bay phần phật trong gió."),
    },
    {
        "mother": "Ngày xưa mẹ cũng từng muốn đứng nhất...",
        "friend": ("Tớ có chuyện buồn: nhà tớ sắp sang Hàn Quốc.", "Tớ sẽ nhớ cậu lắm.", "Tớ cũng vậy. Mình vẫn nhắn tin mỗi tối."),
        "father": "Bạn bè gì nữa, lo mà học.",
        "event": ("Món quà chia tay (sân trường)", "Bạn thân để lại một cuốn sổ và địa chỉ liên lạc.", "Viết trang đầu tiên", '"Hôm nay tớ buồn." Viết ra được là một bước.', "Cất vào cặp", "Cuốn sổ nặng hơn bạn tưởng."),
    },
    {
        "mother": "Cặp sách đâu? Lại để lung tung.",
        "teacher": ("Cô thấy mấy hôm nay em im lặng quá.", "Em đang rất khó khăn ở nhà ạ.", "Cảm ơn em đã tin cô. Cô sẽ cùng em tìm cách."),
        "father": "Còn hai ngày nữa là tổng kết. Liệu mà làm.",
        "event": ("Ghế đá trống (đường về)", "Chỗ hai đứa từng ngồi. Hôm nay chỉ còn lá.", "Nhắn tin cho bạn ấy", 'Bên kia trả lời: "Tớ đây."', "Ngồi một mình", "Trời tối lúc nào không hay."),
    },
    {
        "mother": "Ngày xưa mẹ cũng từng muốn đứng nhất...",
        "teacher": ("Phòng tư vấn của trường luôn mở cho em.", "Em muốn được giúp.", "Tốt lắm. Em không phải tự chịu một mình."),
        "father": "Được. Đó là việc mày phải làm.",
        "event": ("Bức vẽ hồi nhỏ (phòng khách)", "Bức vẽ ngày bé: bạn muốn làm người trồng cây.", "Giữ lại ước mơ", "Bạn vẫn là người có điều mình thích.", "Gấp lại", "Đã lâu không ai hỏi bạn thích gì."),
    },
    {
        "mother": "Tao bỏ đại học vì mày đấy!",
        "teacher": ("Dù điểm thế nào, giá trị của em không nằm ở đó.", "Em sợ tối nay, cô ạ.", "Cô ghi lại số của cô. Cần là gọi ngay, hoặc gọi 111."),
        "father": "Kiểm tra cuối đợt. Mười điểm, không hơn không kém.",
        "event": ("Cuộc gọi từ Hàn Quốc (trên đường)", "Điện thoại rung. Là bạn thân.", "Bắt máy và nói thật", '"Cậu hứa nói với cô nhé. Tớ ở đây."', "Để chuông reo", 'Tin nhắn đến: "Lúc nào gọi lại cũng được."'),
    },
]

MOTHER_LINES = [
    "Ăn nhanh rồi học bài đi.", "Con nhà người ta có ai để mẹ phải nhắc đâu.",
    "Tao thức khuya dậy sớm không phải để nhìn điểm chín.", "Đừng có mà trưng cái mặt đó ra.",
    "Ngày xưa mẹ cũng từng muốn đứng nhất...", "Cặp sách đâu? Lại để lung tung.",
]
FATHER_LINES = [
    "Tivi không phải để cho mày xem.", "Tao đi làm cả ngày, đừng để tao bực thêm.",
    "Bài vở đâu? Đưa đây.", "Lớn rồi, đừng có khóc lóc.",
    "Hồi đó mà được học tiếp thì tao đã khác.", "Vào phòng học đi.",
]
FRIEND_LINES = [
    "Cậu ăn sáng chưa? Tớ còn nửa ổ bánh mì nè.",
    "Hôm qua tớ nghe một bài hát, hay lắm, lát gửi cậu.",
    "Câu cuối đề Toán khó thật, nhỉ?", "Tớ vẽ cậu lên bìa vở rồi này.",
    "Ra về đi ngang cổng cùng tớ nha.", "Cậu cười lên một chút xem nào. Không được cũng không sao.",
    "Ở cạnh cậu tớ không thấy chán bao giờ.",
    "Có gì buồn thì cứ kể, tớ không kể ai khi cậu chưa muốn. Trừ lúc cậu gặp nguy hiểm.",
]
TEACHER_LINES = [
    "Đọc kỹ đề trước khi chọn đáp án nhé.", "Em nhớ uống nước, trông em xanh quá.",
    "Sai một câu là chỗ để mình học thêm.", "Giờ ra chơi em cứ ghé phòng giáo viên.",
    "Cô từng trượt một kỳ thi, rồi mọi thứ vẫn ổn.",
    "Nếu ở nhà không an toàn, em hãy nói ngay với cô.",
]


def pause():
    input("\n( Nhấn Enter để tiếp tục ) ")


def title(text):
    print("\n" + TRANG)
    print(text.center(68))
    print(TRANG)


def choose(prompt, options):
    print("\n" + prompt)
    for i, option in enumerate(options, 1):
        print(f"  {i}. {option}")
    while True:
        raw = input("Chọn: ").strip()
        if raw.isdigit() and 1 <= int(raw) <= len(options):
            return int(raw) - 1
        print("Hãy nhập số lựa chọn hợp lệ.")


def scene(text):
    print("\n" + fill(text, width=68))


def event_scene(day):
    global trust
    name, intro, good, good_result, other, other_result = day["event"]
    title("SỰ KIỆN BÊN LỀ: " + name)
    scene(intro)
    if choose("Bạn sẽ làm gì?", [good, other]) == 0:
        trust += 1
        scene(good_result)
    else:
        scene(other_result)
    pause()


def conversation(day, day_no):
    global trust
    person = "friend" if day_no <= 7 else "teacher"
    name = "Bạn thân" if person == "friend" else "Cô giáo"
    first, answer, response = day[person]
    title("CUỘC TRÒ CHUYỆN - " + name.upper())
    scene(f"{name}: {first}")
    scene("Bạn: " + answer)
    scene(f"{name}: {response}")
    if choose("Bạn có muốn đón nhận sự giúp đỡ không?", ["Nói tiếp và thành thật", "Mỉm cười cho qua"]) == 0:
        trust += 1
        scene("Bạn đã nói ra điều mình đang nghĩ. Người đối diện lắng nghe.")
    else:
        scene("(Bạn mỉm cười cho qua.)")
    pause()


def home_scene(day_no, day):
    low = any(v < 10 for v in scores.values())
    title("TRỞ VỀ NHÀ - ĐÊM NGÀY " + str(day_no))
    scene("Bố: " + day["father"])
    if low:
        reactions = [
            "Dưới 10? Mày học hành thế này à?", "Lại thiếu điểm. Tao nói bao nhiêu lần rồi?",
            "Đưa đây. Cái con số này là sao?", "Tiền học tao đóng để đổi lấy cái này hả?",
            "Đứng yên đó. Nhìn điểm của mày đi.",
        ]
        scene("Bố: " + reactions[(day_no - 1) % len(reactions)])
        scene("Màn hình tối đi. Đêm rất dài. Bạn ngồi lặng trong căn phòng.")
    else:
        reactions = [
            "Toàn 10 thì đã sao, mai mà tụt thì biết tay.", "Được. Đó là việc mày phải làm.",
            "Đừng tưởng thế là giỏi.", "Hừ. Giữ cho được đấy.", "Tiến Phát ngày xưa cũng toàn 10.",
        ]
        scene("Bố: " + reactions[(day_no - 1) % len(reactions)])
        scene("Không ai khen một câu. Bữa cơm im lặng.")
    scene("Mẹ: " + day["mother"])
    pause()


def ending():
    title("ĐÊM CUỐI CÙNG")
    scene("Đêm ngày thứ 10. Căn phòng rất tĩnh. Điện thoại ở ngay cạnh tay bạn.")
    choice = choose("Bạn sẽ làm gì?", ["Gọi 111 để tìm người hỗ trợ", "Nhắn cho cô giáo", "Gấp vở lại, không nói với ai"])
    if choice == 2 and trust < 4:
        title("KẾT THÚC: IM LẶNG")
        scene("Bạn đã giữ tất cả trong lòng. Nhưng câu chuyện chưa đóng lại: vẫn có người sẵn sàng nghe.")
        scene('3:00. Nhiều đêm nối nhau, bạn dần không còn thấy mình vui vì điều gì.')
        scene("Điểm 10 nào cũng không làm căn nhà ấm hơn.")
        scene('Một tin chưa đọc: "Tớ vẫn chờ. Nói lúc nào cũng chưa muộn."')
    else:
        title("KẾT THÚC: BÌNH MINH")
        scene("Người lớn vào cuộc để bạn được an toàn. Con đường còn dài, nhưng bạn không đi một mình.")
        scene("Người ở đầu dây tin bạn: đó không phải lỗi của bạn.")
        scene('"Tớ ở xa, nhưng vẫn nhắn cho cậu mỗi tối."')
        scene('Bạn viết vào vở: "Hôm nay mình đã nói ra."')
    print("\nNếu ngoài đời bạn hoặc ai đó đang gặp nguy hiểm, hãy tìm một người lớn đáng tin cậy và gọi 111 để được hỗ trợ; trường hợp khẩn cấp cần trợ giúp y tế, gọi 115.")


def main():
    title("ĐIỂM MƯỜI - TRUYỆN TƯƠNG TÁC BẰNG CHỮ")
    scene("Bạn là một học sinh lớp 12 đang chịu áp lực phải đạt điểm tuyệt đối. Mỗi ngày là một vòng lặp giữa trường học, những cuộc trò chuyện và căn nhà nặng nề vì kỳ vọng.")
    scene("Hãy đọc câu chuyện và chọn cách phản hồi. Những lần bạn thành thật tìm kiếm sự giúp đỡ sẽ ảnh hưởng đến đoạn kết.")
    pause()

    for day_no, day in enumerate(DAYS, 1):
        title(f"NGÀY {day_no} / 10")
        scene("Buổi sáng. Một ngày mới bắt đầu, nhưng áp lực điểm số vẫn ở đó.")
        scene("Mẹ: " + day["mother"])
        choose("Bạn trả lời thế nào?", ["Dạ, con biết rồi.", "Con mệt quá mẹ ơi."])
        scene("Bạn rời nhà và đến trường.")
        conversation(day, day_no)
        scene("Ngày học trôi qua. Những bài kiểm tra và con số vẫn luôn hiện diện trong suy nghĩ của bạn.")
        event_scene(day)
        home_scene(day_no, day)
        if day_no < 10:
            if day_no == 7:
                scene('Điện thoại sáng: "Mai tớ bay rồi. Đừng chịu một mình nhé."')
            scene(f"Ngày {day_no} khép lại. 3 giờ sáng, chữ trên vở nhòe đi.")
            pause()

    ending()
    print("\nCảm ơn bạn đã đọc Điểm Mười.")


if __name__ == "__main__":
    try:
        main()
    except (KeyboardInterrupt, EOFError):
        print("\nCâu chuyện đã tạm dừng.")
