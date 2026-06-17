#pragma once
#include <afxwin.h>
#include <vector>
#include <algorithm>

class HistogramView : public CStatic
{
public:
    HistogramView();
    virtual ~HistogramView();

    void SetData(const std::vector<int>& histogram);
    void SetIsoValue(double value);
    void SetScalarRange(double min, double max);

protected:
    DECLARE_MESSAGE_MAP()
    afx_msg void OnPaint();

private:
    std::vector<int> m_histogram;
    double m_isoValue = 0;
    double m_minValue = 0;
    double m_maxValue = 255;
    int m_maxBinValue = 0;
};