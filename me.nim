## Điểm Mười, phần 1: lõi game viết bằng Nim
## Biên dịch: nim js -d:release -o:game.js diem_muoi.nim
{.experimental: "dotOperators".}
import std/[dom, jsffi, math, random, sets, strutils]

var THREE {.importc, nodecl.}: JsObject
var dpr {.importc: "devicePixelRatio", nodecl.}: float

type
  Choice = tuple[text: string, act: proc()]
  Npc = tuple[name: string, x, z: float, mesh: JsObject]
  Question = tuple[subject, text: string, answers: seq[string]] # answers[0] là đáp án đúng

const
  Days = 3
  Mom = ["Đầu năm mà dưới 10 thì liệu hồn.",
         "Hôm qua chưa đủ cố. Hôm nay đừng để tao thất vọng.",
         "Con nhà người ta không bao giờ cãi."]
  Friend = [("Cậu trông mệt thế. Tối qua ngủ được không?", "Không, tớ sợ kiểm tra.", "Cảm ơn cậu đã nói thật."),
            ("Ăn chung hộp xôi với tớ nhé?", "Ừ, ở cạnh cậu tớ thấy đỡ hơn.", "Vậy mai tớ mang hai hộp."),
            ("Tay cậu run kìa. Ở nhà có chuyện gì?", "Bố mẹ đánh mắng tớ vì điểm.", "Cậu không đáng bị như vậy. Mình nói với cô nhé.")]
  Goals = ["Nói chuyện với Mẹ", "Đến trường gặp bạn thân", "Vào chỗ ngồi làm bài",
           "Về nhà đưa điểm cho Bố", "Vào phòng, ngồi vào bàn học"]

var
  day = 1
  stage, trust: int
  busy, lowScore: bool
  opts: seq[Choice]
  walls: seq[array[4, float]]
  npcs: seq[Npc]
  held = initHashSet[string]()
  px = 0.0
  pz = 16.0
  yaw = PI
  pitch, last: float
  dragging: bool
  lastX, lastY: int

# ---------- Cảnh 3D ----------
let
  scene = jsNew THREE.Scene()
  renderer = jsNew THREE.WebGLRenderer(js{antialias: true})
  cam = jsNew THREE.PerspectiveCamera(70, 1, 0.1, 90)

scene.background = jsNew THREE.Color(cstring"#596479")
scene.fog = jsNew THREE.Fog(cstring"#596479", 12, 55)
scene.add(jsNew THREE.HemisphereLight(cstring"#c4d0ea", cstring"#39322c", 0.95))
document.body.appendChild(renderer.domElement.to(Element))

proc resize() =
  renderer.setPixelRatio(min(dpr, 2.0))
  renderer.setSize(window.innerWidth, window.innerHeight)
  cam.aspect = window.innerWidth / window.innerHeight
  cam.updateProjectionMatrix()

proc box(w, h, d: float, color: cstring, x, y, z: float, solid = false): JsObject {.discardable.} =
  result = jsNew THREE.Mesh(jsNew THREE.BoxGeometry(w, h, d),
                            jsNew THREE.MeshStandardMaterial(js{color: color}))
  result.position.`set`(x, y, z)
  scene.add(result)
  if solid:
    walls.add([x - w/2 - 0.3, x + w/2 + 0.3, z - d/2 - 0.3, z + d/2 + 0.3])

proc room(z, s: float, wall, floorColor: cstring) =
  box(16, 0.04, 12, floorColor, 0, 0.04, z)
  box(16, 3.4, 0.3, wall, 0, 1.7, z + 6*s, true)
  for x in [-8.0, 8.0]: box(0.3, 3.4, 12, wall, x, 1.7, z, true)
  for x in [-5.0, 5.0]: box(6, 3.4, 0.3, wall, x, 1.7, z - 6*s, true)

proc person(name: string, color: cstring, x, z: float) =
  npcs.add((name, x, z, box(1.2, 1.6, 0.7, color, x, 0.8, z)))

proc buildWorld() =
  box(60, 0.02, 100, "#4a5246", 0, -0.02, 0)
  box(4, 0.02, 30, "#6b6862", 0, 0.02, 0)
  room(-20, -1, "#b5ad8e", "#6d6a63")             # lớp học
  room(20, 1, "#d9cbaa", "#b9a58c")               # nhà
  box(7, 2, 0.1, "#24493a", 0, 1.9, -25.8)        # bảng đen
  for x in [-5.0, -2.0, 2.0, 5.0]:
    for z in [-22.0, -19.0]: box(1.4, 0.8, 0.8, "#7a5a3c", x, 0.4, z, true)
  person("Mẹ", "#8a6f9c", 1.15, 20.6)
  person("Bố", "#3d4356", -1.15, 20.6)
  person("Bạn thân", "#5b7ea6", -3, -16)
  person("Ghế", "#8a6038", 2, -17.8)
  person("Bàn học", "#eeeeee", -6, 24)

# ---------- Hội thoại ----------
let
  goalBox = document.getElementById("q")
  dialog = document.getElementById("d")

proc hud() =
  goalBox.innerHTML = cstring("Ngày " & $day & "/" & $Days & ". <b>" & Goals[stage] & "</b>")

proc c(text: string, act: proc() = nil): Choice = (text, act)

proc pick(i: int) =
  if i < 0 or i >= opts.len: return
  let choice = opts[i]
  opts.setLen(0)
  dialog.style.display = "none"
  busy = false
  if choice.act != nil: choice.act()
  hud()

proc addButton(i: int, text: string) =
  let b = document.createElement("button")
  b.textContent = cstring($(i + 1) & ". " & text)
  b.onclick = proc(e: Event) = pick(i)
  dialog.appendChild(b)

proc say(text: string, list: seq[Choice] = @[c("Tiếp tục")]) =
  busy = true
  held.clear()
  opts = list
  dialog.innerHTML = cstring(text)
  dialog.style.display = "block"
  for i, o in list: addButton(i, o.text)

# ---------- Bài thi ----------
proc questions(): seq[Question] =
  let a = rand(2..6)
  result = @[
    ("Toán", "∫" & $(2*a) & "x dx bằng?", @[$a & "x² + C", $(2*a) & "x² + C", $(2*a) & " + C", $a & "x + C"]),
    ("Vật lý", "Đơn vị cảm ứng từ", @["tesla", "weber", "henry", "volt"]),
    ("Hóa học", "Công thức của glucose", @["C₆H₁₂O₆", "C₁₂H₂₂O₁₁", "C₂H₅OH", "(C₆H₁₀O₅)ₙ"]),
    ("Tiếng Anh", "She has lived here ___ 2010.", @["since", "for", "in", "from"])]
  result.shuffle()

proc ask(list: seq[Question], n, score: int) =
  if n == list.len:
    lowScore = score < list.len
    stage = 3
    say("<b>Bảng điểm</b><br>Đúng " & $score & "/" & $list.len &
        "<br>Bạn phải mang kết quả về cho bố mẹ.")
    return
  let q = list[n]
  var answers = q.answers
  answers.shuffle()
  var choices: seq[Choice]
  proc answer(text: string): Choice =
    c(text, proc() = ask(list, n + 1, score + ord(text == q.answers[0])))
  for text in answers: choices.add(answer(text))
  say("<b>" & q.subject & "</b><br>" & q.text, choices)

# ---------- Cốt truyện ----------
proc ending() =
  say("<b>Trời sắp sáng.</b><br>" &
      (if trust > 0: "Bạn đã nói ra, và có người cùng bạn tìm cách."
       else: "Bạn vẫn giữ trong lòng. Vẫn có người sẵn sàng nghe.") &
      "<br>Nếu bạn hoặc ai đó đang bị đánh, mắng hay thấy không muốn sống: " &
      "gọi <b>111</b>, hoặc <b>115</b> khi nguy hiểm ngay.",
      @[c("Chơi lại", proc() = window.location.reload())])

proc talkFriend() =
  let (opening, reply, answer) = Friend[day - 1]
  say("<b>Bạn thân:</b> " & opening, @[
    c(reply, proc() =
      inc trust
      stage = 2
      say("<b>Bạn thân:</b> " & answer)),
    c("Không có gì đâu.", proc() =
      stage = 2
      say("<b>Bạn thân:</b> Ừ. Lúc nào muốn nói thì tớ vẫn nghe."))])

proc home() =
  let line = if lowScore: "Dưới 10? Mày học hành thế này à?"
             else: "Toàn 10 thì đã sao, mai mà tụt thì biết tay."
  say("<b>Bố:</b> " & line, @[
    c("Con xin lỗi.", proc() = stage = 4),
    c("(Im lặng)", proc() = stage = 4)])

proc night() =
  if day == Days:
    ending()
    return
  say("Ngày " & $day & " khép lại.", @[c("Sang ngày mới", proc() =
    inc day
    stage = 0
    px = 0
    pz = 16
    yaw = PI)])

proc interact() =
  if busy: return
  var best = ""
  var nearest = 2.6
  for n in npcs:
    let dist = hypot(n.x - px, n.z - pz)
    if dist < nearest:
      nearest = dist
      best = n.name
  if best == "": return
  if stage == 0 and best == "Mẹ":
    say("<b>Mẹ:</b> " & Mom[day - 1], @[c("Dạ.", proc() = stage = 1)])
  elif stage == 1 and best == "Bạn thân": talkFriend()
  elif stage == 2 and best == "Ghế": ask(questions(), 0, 0)
  elif stage == 3 and best in ["Bố", "Mẹ"]: home()
  elif stage == 4 and best == "Bàn học": night()
  else: say("<b>" & best & ":</b> Chưa đến lúc.")

# ---------- Điều khiển ----------
proc keyCode(e: Event): string = $(e.toJs.code.to(cstring))

window.addEventListener("keydown", proc(e: Event) =
  let code = keyCode(e)
  held.incl(code)
  if code == "KeyE": interact()
  elif code.startsWith("Digit"): pick(parseInt(code[5..^1]) - 1))
window.addEventListener("keyup", proc(e: Event) = held.excl(keyCode(e)))
window.addEventListener("blur", proc(e: Event) = held.clear())
window.addEventListener("resize", proc(e: Event) = resize())

let canvas = renderer.domElement.to(Element)
canvas.addEventListener("pointerdown", proc(e: Event) =
  let m = MouseEvent(e)
  dragging = true
  lastX = m.clientX
  lastY = m.clientY)
window.addEventListener("pointerup", proc(e: Event) = dragging = false)
window.addEventListener("pointermove", proc(e: Event) =
  if not dragging: return
  let m = MouseEvent(e)
  yaw -= float(m.clientX - lastX) * 0.006
  pitch = clamp(pitch - float(m.clientY - lastY) * 0.004, -0.7, 0.7)
  lastX = m.clientX
  lastY = m.clientY)

proc isFree(x, z: float): bool =
  for w in walls:
    if x > w[0] and x < w[1] and z > w[2] and z < w[3]: return false
  true

proc loop(t: float) =
  discard window.requestAnimationFrame(loop)
  let dt = min((t - last) / 1000, 0.05)
  last = t
  if not busy:
    let
      f = float(ord("KeyW" in held) - ord("KeyS" in held))
      r = float(ord("KeyD" in held) - ord("KeyA" in held))
      len = hypot(f, r)
      v = 4 * dt / (if len > 0: len else: 1.0)
      fx = -sin(yaw)
      fz = -cos(yaw)
      x = px + (fx*f - fz*r) * v
      z = pz + (fz*f + fx*r) * v
    if isFree(x, pz): px = x
    if isFree(px, z): pz = z
  cam.position.`set`(px, 1.55, pz)
  cam.rotation.`set`(pitch, yaw, 0, cstring"YXZ")
  renderer.render(scene, cam)

randomize()
resize()
buildWorld()
hud()
say("<b>Điểm Mười</b><br><small>Game có cảnh bạo hành gia đình. " &
    "WASD đi, kéo chuột để nhìn, E tương tác, phím 1–4 để chọn.</small>",
    @[c("Bắt đầu")])
discard window.requestAnimationFrame(loop)
