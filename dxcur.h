#pragma once

#include <vector>

#include <tchar.h>
#include <DxLib.h>
#include <sancur.h>
#include <stdcur.h>

#undef PlaySound

#define COLOR_WHITE  GetColor(255, 255, 255)
#define COLOR_GRAY   GetColor(127, 127, 127)
#define COLOR_BLACK  GetColor(  0,   0,   0)
#define COLOR_RED    GetColor(255,   0,   0)
#define COLOR_YELLOW GetColor(255, 255,   0)
#define COLOR_GREEN  GetColor(  0, 191,   0) /* (0,255,0)だと明るすぎる */
#define COLOR_CYAN   GetColor(  0, 255, 255)
#define COLOR_BLUE   GetColor(  0,   0, 255)

#define DXLIB_PIC_HAND_DEFAULT  -1
#define DXLIB_SND_HAND_DEFAULT  -1
#define DXLIB_FILE_HAND_DEFAULT  0 /* なぜかfileだけ0なので注意 */

#define DXLIB_PIC_NULL  DXLIB_PIC_HAND_DEFAULT
#define DXLIB_SND_NULL  DXLIB_SND_HAND_DEFAULT
#define DXLIB_FILE_NULL DXLIB_FILE_HAND_DEFAULT

typedef unsigned int DxColor_t; /* DXライブラリの色情報であることを示す型。unsigned int型 */
typedef int DxPic_t; /* DXライブラリのグラフィックのハンドルであることを示す型。int型 */
typedef int DxSnd_t; /* DXライブラリのサウンドのハンドルであることを示す型。int型 */
typedef int Dx3Dobj_t; /* DXライブラリの3Dモデルのハンドルであることを示す型。int型 */
typedef int Dx3Danim_t; /* DXライブラリの3Dアニメーションのハンドルであることを示す型。int型 */
typedef int DxFile_t; /* DXライブラリのファイルのハンドルであることを示す型。int型 */
typedef int DxTime_t; /* DXライブラリのGetNowCount()等で取得した時間であることを示す型。int型 */

/* TODO: ファイル整理いるか? */
#include <dxdraw.h>

/* DeleteGraphを自動でやるクラス */
class dxcur_pic_c {
private:
	DxPic_t pic = DXLIB_PIC_NULL;
	tstring path = _T("");

private:
	void LoadBase(const TCHAR *path);
	void LoadBase(const tstring &path);
	void DeleteBase(void);

public:
	dxcur_pic_c();
	dxcur_pic_c(const TCHAR *path);
	dxcur_pic_c(const tstring &path);
	~dxcur_pic_c();
	dxcur_pic_c(const dxcur_pic_c &obj);
	dxcur_pic_c &operator=(const dxcur_pic_c &obj);
	dxcur_pic_c(dxcur_pic_c &&obj) noexcept;
	dxcur_pic_c &operator=(dxcur_pic_c &&obj) noexcept;

public:
	DxPic_t handle(void) const;
	void reload(const TCHAR *path);
	void reload(const tstring &path);
	bool IsValid(void) const;
};

/* LoadDivGraph関連 */
class dxcur_divpic_c {
	bool usable = false;
	std::vector<DxPic_t> pic;
	tstring path = _T("");

private:
	void LoadBase(const tstring &path, int AllNum, int XNum, int YNum); /* XSizeとYSizeを自動計算する */
	void LoadBase(const tstring &path, int AllNum, int XNum, int YNum, int XSize, int YSize);
	void DeleteBase(void);

public:
	dxcur_divpic_c(void);
	dxcur_divpic_c(const tstring &path, int AllNum, int XNum, int YNum); /* XSizeとYSizeを自動計算する */
	dxcur_divpic_c(const tstring &path, int AllNum, int XNum, int YNum, int XSize, int YSize);
	dxcur_divpic_c(dxcur_divpic_c &&obj) noexcept;
	dxcur_divpic_c& operator=(dxcur_divpic_c &&obj) noexcept;
	~dxcur_divpic_c();

	DxPic_t handle(size_t n) const;
	void reload(const tstring &path, int AllNum, int XNum, int YNum); /* XSizeとYSizeを自動計算する */
	void reload(const tstring &path, int AllNum, int XNum, int YNum, int XSize, int YSize);
	void clear(void);
	bool IsValid(void) const;
};

/* 同じ音声が2回以上同じタイミングでなることを防いだクラス */
class dxcur_snd_c {
private:
	DxTime_t Btime = 0; // 前回ならした時間
	DxTime_t Gtime = 10; // 回避する時間
	DxSnd_t mat = DXLIB_SND_NULL; // 音声ハンドル
	tstring path = _T("");

private:
	void LoadBase(const tstring &path);
	void DeleteBase(void);

public:
	dxcur_snd_c();
	dxcur_snd_c(const tstring &path);
	~dxcur_snd_c();

public:
	DxSnd_t handle(void) const;
	void reload(const tstring &path);
	void SetSound(const tstring &path);
	void SetVolume(int val);
	void PlaySound(bool loop = false);
	bool IsValid(void) const;
};

/**
 * @brief カメラを司るクラス。
 * @details カメラをx方向に10px動かすと、実際に描画される位置はx方向に-10pxずれる。位置の基準はカメラ左上。
 * カメラを2倍ズームにすると、描画されるものが2倍に大きくなる。ズームの中心はカメラ中央。
 * カメラを時計回りに30度回すと、実際に描画されるものは反時計周りに30度回る。回転の中心はカメラ中央。
 * カメラ位置の計算の順序は、位置->拡大->回転。
 * ウィンドウサイズを変えたらupdateWindowSize()で更新しないといけない。
 */
class dxcur_camera_c {
private:
	int xpos = 0;
	int ypos = 0;

	double zoom = 1.0;
	double rot  = 0.0; /* 単位はrad */

	int window_sizeX = 640;
	int window_sizeY = 480;

public:
	dxcur_camera_c(void);

	void rot_xy_pos(double &x, double &y, double rot) const;
	void WorldToScreen(double &x, double &y) const;
	void ScreenToWorld(double &x, double &y) const;
	void reset(void);

	void updateWindowSize(void);

	void drawpic(double x, double y, DxPic_t pic) const;
	void drawpicTurn(double x, double y, DxPic_t pic) const;
	void drawpicDeformationRad(double x, double y, double size, double rot, DxPic_t pic, bool turn = false) const;
	void drawpicDeformationDeg(double x, double y, double size, double rot, DxPic_t pic, bool turn = false) const;

	void setX(int x);
	void setY(int y);
	void setZoom(double zoom);
	void setAngleRad(double angle);
	void setAngleDeg(double angle);

	int getX(void) const;
	int getY(void) const;
	double getZoom(void) const;
	double getAngleRad(void) const;
	double getAngleDeg(void) const;
};

/**
 * @brief キーボード入力を管理するクラス。
 * @details DXライブラリでは、キーを押しているか、押していないかしか分からない。
 * このクラスでは、キーを押した瞬間、離した瞬間、長押し中などの状態を取得できる。
 * クラス生成直後に押されていたキーは、押し直さないと反応しないようにしてある。
 * ・usage
 * 毎フレームupdate()を呼ぶ。
 * 押した瞬間のキーはGetKeyPushOnce()で取得する。
 * 長押しも含めて確認したい場合はGetKeyPulseOnce()で取得する。
 * 特定のキーの状態を確認したい場合はGetKeyState()で取得する。引数はDxLibのキーコード。
 */
class dxcur_key_c {
private:
	struct {
		bool active = false; /* クラス生成した直後の暴発防止 */
		uint hold = 2;
		uint rele = 0;
		DxTime_t ptime = 0; /* 前回押した時間 */
		DxTime_t rtime = 0; /* 前回離した時間 */
		DxTime_t btime = 0;
	} key[256];

	DxTime_t hold_time  = 500; /* 長押し判定までにかかる時間 */
	DxTime_t hold_pulse = 125; /* 長押し中に反応する間隔 */

public:
	void update(void);
	int GetKeyState(uint n);
	int GetKeyPushOnce(void);
	int GetKeyPulseOnce(void);
};

class dxcur_ui_elem_c {
private:
	int left  = 0;
	int up    = 0;
	int right = 0;
	int down  = 0;
	dxcur_pic_c pic;

public:
	bool box_en = false;
	DxColor_t box_color = COLOR_WHITE;

	tstring text = _T("");
	DxColor_t text_color = COLOR_WHITE;

	dxcur_ui_elem_c(void) = default;
	dxcur_ui_elem_c(int a_left, int a_up, int a_right, int a_down);

	void draw(void) const;
	void SetPosition(int a_left, int a_up, int a_right, int a_down);
	void SetPicture(const TCHAR *path);
	void SetPosByPicture(void);
	bool IsInArea(int x, int y) const;
};

class dxcur_mouse_item_c {
private:
	int NowMouseX = 0;
	int NowMouseY = 0;
	std::vector<dxcur_ui_elem_c> vec;

public:
	dxcur_mouse_item_c(void);
	dxcur_ui_elem_c &operator[](size_t n);
	void AddItem(const dxcur_ui_elem_c &item);

private:
	int SearchInArea(int x, int y) const;

public:
	void update(void);
	void draw(void) const;

private:
	int GetClickedItemBase(int btn) const;

public:
	int GetClickedItem(void) const;
	int GetRightClickedItem(void) const;
	int GetMouseOveredItem(void) const;
};

class dxcur_number_pic_c {
private:
	dxcur_divpic_c pic; /* 0~9=数字, 10=ドット, 11=プラス, 12,マイナス */

	int pointsizeX = 25;
	int picsizeX = 60;
	int picsizeY = 86;
	int gapX = 0;

	void DrawNumOnce(int &x, int y, char num, double size) const;
	void DrawPoint(int &x, int y, double size) const;
	void DrawPlus(int &x, int y, double size) const;
	void DrawMinus(int &x, int y, double size) const;
	uint GetPicSize(uint num, double size) const;

public:
	dxcur_number_pic_c(void);
	dxcur_number_pic_c(const tstring &path);

	void DrawNum(int x, int y, double size, int num, bool sign = false) const;
	void DrawNumRight(int right, int up, double size, uint num, bool sign = false) const;
	void DrawFloat(int x, int y, double size, double num, uint under, bool sign = false) const;
	void DrawUnderFloat(int x, int y, double size, double num, uint under) const;

	void SetPic(const tstring &path);
	void SetPointSizeX(int val);
	void SetPicGapAll(int val);
};

class dxcur_alphabet_pic_c {
private:
	dxcur_divpic_c pic;
	int picsizeX = 0;
	int picsizeY = 0;
	int gapX[0x60] = {};

	void DrawCharOnce(int &x, int y, TCHAR c, double size) const;
	uint GetPicSize(const tstring &c, double size) const;

public:
	dxcur_alphabet_pic_c(void);
	dxcur_alphabet_pic_c(const tstring &path);

	void DrawString(int x, int y, double size, const tstring &s) const;
	void DrawStringRight(int right, int up, double size, const tstring &s) const;

	void SetPic(const tstring &path);
	void SetPicSizeAll(int val);
	void SetPicSize(int val, int index);
};

/**
 * @brief ウィンドウの枠を描画するクラス。
 */
class dxcur_window_pic_c {
private:
	dxcur_divpic_c pic;

public:
	dxcur_window_pic_c(void) = default;
	dxcur_window_pic_c(const tstring &path);
	void reload(const tstring &path);
	void draw(int left, int up, int right, int down) const;
};

extern int GetRandBetween(int min, int max);
extern int GetMouseKeyCur(int* key, int* posX, int* posY, int* PR);
extern void AvoidKeyRush();
extern void InputAllKeyHold();
extern int GetKeyHold(int n);
extern int GetKeyPushOnce(bool update_fg = false);
extern void AvoidKeyBug();
extern int keycur(int const* const mat, int num);
extern void DrawLineCurveDiv(int x1, int y1, int x2, int y2, char mode, intx100_t start,
	intx100_t end, uint color, int thick);
extern void DrawLineCurve(int x1, int y1, int x2, int y2, char mode, unsigned int color, int thick);
