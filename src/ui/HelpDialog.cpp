#include "HelpDialog.h"

#include <QTextBrowser>
#include <QVBoxLayout>

namespace {

// The Windows 7 Help and Support styling: white page, blue collapsible
// section headings, blue task links (decorative here) and grey asides.
const char *kHelpHtml = R"(
<style>
  body { background: white; color: #1a1a1a; }
  .link { color: #0066cc; }
  .aside { color: #555555; }
</style>
<body>

<p style="font-size:17pt; color:#333333;">扫雷：玩法</p>

<p>扫雷是一种具有迷惑性的对记忆和推理能力的简单测试，
它是长久以来最受欢迎的 Windows 游戏之一。
游戏目标：找出空方块并避免触雷。</p>
<p>听起来很容易，不是吗？</p>

<p style="font-size:11pt; color:#1570c4;"><b>&#9660; To start a game</b></p>
<ol>
  <li><span class="link">&#10140; 点击以打开游戏</span></li>
  <li>双击 <b>扫雷</b>.<br>
      <span class="aside">(没有找到？有可能在 Windows Game
      下，详细可查看 <span class="link">我的游戏在
      哪里？</span>)</span></li>
  <li>选择不同的难度: 初级、中级或高级。</li>
  <li>To start, click a tile.</li>
</ol>

<p style="font-size:11pt; color:#1570c4;"><b>&#9660; 如果要保存游戏</b></p>
<ul>
  <li>如果您想要稍后结束游戏，你可以退出游戏并点击 <b>保存</b>。 
      下次再游玩时，会先询问您是否继续上次的游戏。
      如果您愿意，点击 <b>是</b>。</li>
</ul>

<p style="font-size:11pt; color:#1570c4;"><b>&#9660; To change game options</b></p>
<p>You can adjust the difficulty level, turn animation on and off, and
more.</p>
<ol>
  <li><span class="link">&#10140; Click to open Games.</span></li>
  <li>Double-click <b>Minesweeper</b>.<br>
      <span class="aside">(Don't see it? You might need to turn on
      Windows Games. See <span class="link">Where are my
      games?</span>)</span></li>
  <li>Click the <b>Game</b> menu, and then click <b>Options</b>.</li>
  <li>Make your choices, and then click <b>OK</b>.</li>
</ol>

<p style="font-size:11pt; color:#1570c4;"><b>&#9660; To customize the game's appearance</b></p>
<p>You can change the board color, and whether it conceals mines or
flowers.</p>
<ol>
  <li><span class="link">&#10140; Click to open Games.</span></li>
  <li>Double-click <b>Minesweeper</b>.<br>
      <span class="aside">(Don't see it? You might need to turn on
      Windows Games. See <span class="link">Where are my
      games?</span>)</span></li>
  <li>Click the <b>Game</b> menu, and then click
      <b>Change Appearance</b>.</li>
  <li>Make your choices, and then click <b>OK</b>.</li>
</ol>

<p style="font-size:17pt; color:#333333;">扫雷：规则和基本要求</p>

<p style="font-size:10pt;"><b>游戏目标</b></p>
<p>找出空方块，同时避免触雷。
清除扫雷区的速度越快，得分就越高。</p>

<p style="font-size:10pt;"><b>扫雷区</b></p>
<p>扫雷有三个标准扫雷区可供选择，
各扫雷区的扫雷难度依次递增。</p>
<ul>
  <li><b>初级:</b> 81 个方块, 10 个雷</li>
  <li><b>中级:</b> 256 个方块, 40 个雷</li>
  <li><b>高级:</b> 480 个方块, 99 个雷</li>
</ul>
<p>还可以通过单击<b>“游戏”</b>菜单，
然后单击<b>“选项”</b>创建自定义扫雷区。
扫雷游戏支持最多有 720 个方块和 668 个雷的扫雷区。
</p>

<p style="font-size:10pt;"><b>玩法</b></p>
<p>扫雷的游戏规则非常简单：</p>
<ul>
  <li>挖开地雷，游戏即告结束。</li>
  <li>挖开空方块，可以继续玩。</li>
  <li>挖开数字，则表示在其周围的八个方块中共有多少个雷，
  可以使用该信息推断能够安全单击附近的哪些方块。</li>
</ul>

<p style="font-size:10pt;"><b>Hints and tips</b></p>
<ul>
  <li><b>Mark the mines.</b> If you suspect a square conceals a mine,
      right-click it. This puts a flag on the square. (If you're not
      sure, right-click again to make it a question mark.)</li>
  <li><b>Study the patterns.</b> If three squares in a row display
      2-3-2, then you know three mines are probably lined up beside that
      row. If a square says 8, every surrounding square is mined.</li>
  <li><b>Explore the unexplored.</b> Not sure where to click next? Try
      clearing some unexplored territory. You're better off clicking in
      the middle of unmarked squares than in an area you suspect is
      mined.</li>
</ul>

<p align="center"><img src=":/assets/helpBoard.png"></p>

</body>
)";

} // namespace

HelpDialog::HelpDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle(tr("扫雷帮助"));
    resize(543, 700);   // the original help window's proportions

    auto *v = new QVBoxLayout(this);
    v->setContentsMargins(0, 0, 0, 0);

    auto *page = new QTextBrowser;
    page->setOpenExternalLinks(false);
    page->setFrameShape(QFrame::NoFrame);
    page->document()->setDocumentMargin(18);
    page->setHtml(QString::fromUtf8(kHelpHtml));
    v->addWidget(page);
}
