#pragma once

// 类似于系统MB_OK风格的MessageBox，模态对话框，点击关闭按钮返回IDCANCEL
// 点击确认按钮返回IDOK.
class MyMessageBox: public WindowImplBase
{
	DUI_DECLARE_MESSAGE_MAP();
public:
	MyMessageBox(LPCTSTR title);
	~MyMessageBox();

	static UINT ShowMessageBox(HWND hwnd, LPCTSTR content);
	UINT DoModal(HWND parent);
	void SetTitle(LPCTSTR title);

private:
	// override from WindowImplBase.
	virtual LPCTSTR GetWindowClassName() const override;
	virtual CDuiString GetSkinFile() override;
	virtual void InitWindow() override;
	virtual LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) override;

	void OnClickConfirm(TNotifyUI& notify);
	void OnCloseWind(TNotifyUI& notify);

	std::wstring m_title;
};

