#include "pch.h"
#include "HistogramView.h"

HistogramView::HistogramView() = default;
HistogramView::~HistogramView() = default;

BEGIN_MESSAGE_MAP(HistogramView, CStatic)
    ON_WM_PAINT()
END_MESSAGE_MAP()

void HistogramView::SetData(const std::vector<int>& histogram)
{
    m_histogram = histogram;
    if (!m_histogram.empty()) {
        m_maxBinValue = *std::max_element(m_histogram.begin(), m_histogram.end());
    }
    Invalidate();
}

void HistogramView::SetIsoValue(double value)
{
    m_isoValue = value;
    Invalidate();
}

void HistogramView::SetScalarRange(double min, double max)
{
    m_minValue = min;
    m_maxValue = max;
    Invalidate();
}

void HistogramView::OnPaint()
{
    CPaintDC dc(this);

    CRect rect;
    GetClientRect(&rect);

    // ?????
    dc.FillSolidRect(rect, RGB(0, 0, 0));

    if (m_histogram.empty() || m_maxBinValue <= 0)
        return;

    // ????????????
    const int margin = 20;
    CRect plotRect = rect;
    plotRect.DeflateRect(margin, margin);

    // ??????????
    CPen axisPen(PS_SOLID, 1, RGB(255, 255, 255));
    CPen* oldPen = dc.SelectObject(&axisPen);

    dc.MoveTo(plotRect.left, plotRect.bottom);
    dc.LineTo(plotRect.right, plotRect.bottom);
    dc.MoveTo(plotRect.left, plotRect.bottom);
    dc.LineTo(plotRect.left, plotRect.top);

    // ????????
    dc.SetTextColor(RGB(0, 0, 0));
    dc.SetBkMode(TRANSPARENT);

    // X????
    int step = static_cast<int>((m_maxValue - m_minValue) / 5);
    for (int i = 0; i <= 5; i++) {
        int value = static_cast<int>(m_minValue + i * step);
        int x = plotRect.left + static_cast<int>((i / 5.0) * plotRect.Width());

        CString label;
        label.Format(_T("%d"), value);
        CSize size = dc.GetTextExtent(label);

        dc.MoveTo(x, plotRect.bottom);
        dc.LineTo(x, plotRect.bottom + 5);
        dc.TextOut(x - size.cx / 2, plotRect.bottom + 5, label);
    }

    // Y????
    int maxLabel = static_cast<int>(m_maxBinValue * 1.1);
    step = maxLabel / 5;
    for (int i = 0; i <= 5; i++) {
        int value = i * step;
        int y = plotRect.bottom - static_cast<int>((i / 5.0) * plotRect.Height());

        CString label;
        label.Format(_T("%d"), value);
        CSize size = dc.GetTextExtent(label);

        dc.MoveTo(plotRect.left, y);
        dc.LineTo(plotRect.left - 5, y);
        dc.TextOut(plotRect.left - size.cx - 5, y - size.cy / 2, label);
    }

    // ???????
    dc.TextOut(plotRect.left, plotRect.top - 15, _T("Histogram"));

    // ????????
    CPen histPen(PS_SOLID, 1, RGB(100, 100, 255));
    dc.SelectObject(&histPen);

    int binCount = static_cast<int>(m_histogram.size());
    if (binCount > 0) {
        double binWidth = static_cast<double>(plotRect.Width()) / binCount;

        for (int i = 0; i < binCount; i++) {
            if (m_histogram[i] > 0) {
                int barHeight = static_cast<int>((static_cast<double>(m_histogram[i]) / m_maxBinValue) * plotRect.Height());
                int x = plotRect.left + static_cast<int>(i * binWidth);
                int y = plotRect.bottom - barHeight;

                CRect bar(x, y, x + static_cast<int>(binWidth), plotRect.bottom);
                dc.FillSolidRect(bar, RGB(200, 200, 255));
                dc.Rectangle(bar);
            }
        }
    }

    // ??????????
    if (m_isoValue >= m_minValue && m_isoValue <= m_maxValue) {
        double normalizedValue = (m_isoValue - m_minValue) / (m_maxValue - m_minValue);
        int x = plotRect.left + static_cast<int>(normalizedValue * plotRect.Width());

        CPen isoPen(PS_SOLID, 2, RGB(255, 0, 0));
        dc.SelectObject(&isoPen);

        dc.MoveTo(x, plotRect.top);
        dc.LineTo(x, plotRect.bottom);

        // ??????????
        CString isoLabel;
        isoLabel.Format(_T("Iso: %.1f"), m_isoValue);
        dc.SetTextColor(RGB(255, 0, 0));
        dc.TextOut(x + 5, plotRect.top, isoLabel);
    }

    dc.SelectObject(oldPen);
}