// =============================================================================
// CXTPReportNavigator.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTPReportNavigator.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/ReportControl
#include "stdafx.h"
#include "Resource.h"
#include "Common/XTPResourceManager.h"
#include "Common/XTPDrawHelpers.h"
#include "Common/XTPImageManager.h"
#include "Common/XTPVC80Helpers.h"
#include "XTPReportNavigator.h"
#include "XTPReportControl.h"
#include "XTPReportRecord.h"
#include "XTPReportRecordItem.h"
#include "XTPReportColumn.h"
#include "XTPReportColumns.h"
#include "XTPReportInplaceControls.h"

CXTPReportNavigator::CXTPReportNavigator(CXTPReportControl* pReportControl)
	: m_pReportControl(pReportControl), m_bCurrentFocusInHeadersRows(FALSE), m_bCurrentFocusInFootersRows(FALSE)
{

}

CXTPReportNavigator::~CXTPReportNavigator()
{
}

void CXTPReportNavigator::MoveDown(BOOL bSelectBlock, BOOL bIgnoreSelection)
{
	if  (!m_pReportControl)
		return;

	CXTPReportRow* pNextRow = NULL;
	CXTPReportRow* pFocusedRow = m_pReportControl->GetFocusedRow();

	if (m_bCurrentFocusInHeadersRows)
	{
		pNextRow = m_pReportControl->m_pHeaderRows->GetNext(pFocusedRow, m_pReportControl->m_bSkipGroupsFocus);

		// from the last header row jump to the first visible body row
		if (pFocusedRow == pNextRow)
		{
			MoveFirstVisibleRow(xtpRowTypeBody);
		}
		else
		{
			m_pReportControl->SetFocusedRow(pNextRow, bSelectBlock, bIgnoreSelection);
		}
	}
	else if (m_bCurrentFocusInFootersRows)
	{
		m_pReportControl->SetFocusedRow(
				m_pReportControl->m_pFooterRows->GetNext(pFocusedRow, m_pReportControl->m_bSkipGroupsFocus),
				bSelectBlock,
				bIgnoreSelection);
	}
	else
	{
		// body rows
		pNextRow = m_pReportControl->m_pRows->GetNext(pFocusedRow, m_pReportControl->m_bSkipGroupsFocus);

		if (pNextRow)
		{
			// from the last body row jump to the first header row
			if (m_pReportControl->m_nFocusedRow == pNextRow->GetIndex())
			{
				if (m_pReportControl->IsFooterRowsVisible() && m_pReportControl->IsFooterRowsAllowAccess())
					MoveFirstVisibleRow(xtpRowTypeFooter);
			}
			else
			{
				m_pReportControl->SetFocusedRow(pNextRow, bSelectBlock, bIgnoreSelection);
			}
		}
	}
}

void CXTPReportNavigator::MoveUp(BOOL bSelectBlock, BOOL bIgnoreSelection)
{
	if  (!m_pReportControl)
		return;

	CXTPReportRow* pPrevRow = NULL;
	CXTPReportRow* pFocusedRow = m_pReportControl->GetFocusedRow();

	if (m_bCurrentFocusInHeadersRows)
	{
		m_pReportControl->SetFocusedRow(
			m_pReportControl->m_pHeaderRows->GetPrev(pFocusedRow, m_pReportControl->m_bSkipGroupsFocus),
			bSelectBlock,
			bIgnoreSelection);
	}
	else if (m_bCurrentFocusInFootersRows)
	{
		pPrevRow = m_pReportControl->m_pFooterRows->GetPrev(pFocusedRow, m_pReportControl->m_bSkipGroupsFocus);

		// from the first footer row jump to the last visible body row
		if (pFocusedRow == pPrevRow)
		{
			MoveLastVisibleRow(xtpRowTypeBody);
		}
		else
		{
			m_pReportControl->SetFocusedRow(pPrevRow, bSelectBlock, bIgnoreSelection);
		}
	}
	else
	{
		// body rows
		pPrevRow = m_pReportControl->m_pRows->GetPrev(pFocusedRow, m_pReportControl->m_bSkipGroupsFocus);

		if (pPrevRow)
		{
			// from the first body row jump to the last header row
			if (m_pReportControl->m_nFocusedRow == pPrevRow->GetIndex())
			{
				if (m_pReportControl->IsHeaderRowsVisible() && m_pReportControl->IsHeaderRowsAllowAccess())
					MoveLastVisibleRow(xtpRowTypeHeader);
			}
			else
			{
				m_pReportControl->SetFocusedRow(pPrevRow, bSelectBlock, bIgnoreSelection);
			}
		}
	}
}

void CXTPReportNavigator::MovePageDown(BOOL bSelectBlock, BOOL bIgnoreSelection)
{
	if  (!m_pReportControl)
		return;

	int nCurrentRowIndex = m_pReportControl->m_nFocusedRow != -1 ? m_pReportControl->m_nFocusedRow : 0;
	nCurrentRowIndex = min(
		m_pReportControl->m_pRows->GetCount() - 1,
		nCurrentRowIndex + m_pReportControl->GetReportAreaRows(nCurrentRowIndex, true));

	m_pReportControl->SetFocusedRow(
		m_pReportControl->m_pRows->GetAt(nCurrentRowIndex),
		bSelectBlock,
		bIgnoreSelection);
}

void CXTPReportNavigator::MovePageUp(BOOL bSelectBlock, BOOL bIgnoreSelection)
{
	if  (!m_pReportControl)
		return;

	int nCurrentRowIndex = m_pReportControl->m_nFocusedRow != -1 ? m_pReportControl->m_nFocusedRow : 0;
	nCurrentRowIndex = max(0, nCurrentRowIndex - m_pReportControl->GetReportAreaRows(nCurrentRowIndex, false));

	m_pReportControl->SetFocusedRow(
		m_pReportControl->m_pRows->GetAt(nCurrentRowIndex),
		bSelectBlock,
		bIgnoreSelection);
}

void CXTPReportNavigator::MoveFirstRow(BOOL bSelectBlock, BOOL bIgnoreSelection)
{
	if  (!m_pReportControl)
		return;

	m_pReportControl->SetFocusedRow(
		m_pReportControl->m_pRows->GetAt(0),
		bSelectBlock,
		bIgnoreSelection);
}

void CXTPReportNavigator::MoveLastRow(BOOL bSelectBlock, BOOL bIgnoreSelection)
{
	if  (!m_pReportControl)
		return;

	m_pReportControl->SetFocusedRow(
		m_pReportControl->m_pRows->GetAt(m_pReportControl->m_pRows->GetCount() - 1),
		bSelectBlock,
		bIgnoreSelection);
}

void CXTPReportNavigator::MoveToRow(int nRowIndex, BOOL bSelectBlock, BOOL bIgnoreSelection)
{
	if  (!m_pReportControl)
		return;

	int nCurrentRowIndex = max(0, nRowIndex);
	nCurrentRowIndex = min(nCurrentRowIndex, m_pReportControl->m_pRows->GetCount() - 1);
	if (nCurrentRowIndex < 0)
	{
		return;
	}

	m_pReportControl->SetFocusedRow(
		m_pReportControl->m_pRows->GetAt(nCurrentRowIndex),
		bSelectBlock,
		bIgnoreSelection);
}

void CXTPReportNavigator::BeginEdit()
{
	if  (!m_pReportControl)
		return;

	m_pReportControl->AdjustScrollBars();
	m_pReportControl->RedrawControl();
	m_pReportControl->UpdateWindow();

	CXTPReportRow* pFocusedRow = m_pReportControl->GetFocusedRow();

	if (m_pReportControl->m_pFocusedColumn &&
		pFocusedRow && pFocusedRow->GetRecord())
	{
		XTP_REPORTRECORDITEM_ARGS itemArgs(m_pReportControl, pFocusedRow, m_pReportControl->m_pFocusedColumn);

		if (itemArgs.pItem && itemArgs.pItem->IsAllowEdit(&itemArgs))
		{
			if (!m_pReportControl->IsVirtualMode())
			{
				m_pReportControl->EnsureVisible(pFocusedRow);
			}

			m_pReportControl->EditItem(&itemArgs);

			if (m_pReportControl->GetInplaceEdit()->GetSafeHwnd() &&
				m_pReportControl->GetInplaceEdit()->GetItem() == itemArgs.pItem)
			{
				CXTPReportRecordItemEditOptions* pEditOptions = itemArgs.pItem->GetEditOptions(itemArgs.pColumn);
				if (pEditOptions && pEditOptions->m_bSelectTextOnEdit)
				{
					m_pReportControl->GetInplaceEdit()->SetSel(0, -1);
				}
				else
				{
					CString str;
					m_pReportControl->GetInplaceEdit()->GetWindowText(str);
					m_pReportControl->GetInplaceEdit()->SetSel(str.GetLength(), str.GetLength());
				}
			}
		}
	}
}

void CXTPReportNavigator::MoveLeftRight(BOOL bBack, BOOL bSelectBlock, BOOL bIgnoreSelection)
{
	if  (!m_pReportControl)
		return;

	CXTPReportControl::CUpdateContext updateContext(m_pReportControl);

	CXTPReportRow* pFocusedRow = m_pReportControl->GetFocusedRow();
	CXTPReportColumn* pFocusedColumn = m_pReportControl->GetNextFocusableColumn(pFocusedRow,
		m_pReportControl->m_pFocusedColumn ? m_pReportControl->m_pFocusedColumn->GetIndex() : -1,
		bBack ? -1 : 1);

	if (pFocusedColumn)
	{
		m_pReportControl->SetFocusedColumn(pFocusedColumn);
	}
	else
	{
		CXTPReportRows* pRows;
		int nFocusedRow = m_pReportControl->GetFocusedRow() ? m_pReportControl->GetFocusedRow()->GetIndex() : -1;
		switch(pFocusedRow->GetType())
		{
			case xtpRowTypeHeader : pRows = m_pReportControl->GetHeaderRows(); break;
			case xtpRowTypeFooter : pRows = m_pReportControl->GetFooterRows(); break;
			default : pRows = m_pReportControl->GetRows(); break;
		}
		CXTPReportRow* pRow = bBack ? pRows->GetPrev(pFocusedRow, FALSE) : pRows->GetNext(pFocusedRow, FALSE);
		if (pRow && pRow->GetIndex() != nFocusedRow)
		{
			m_pReportControl->SetFocusedRow(pRow, bSelectBlock, bIgnoreSelection);
			m_pReportControl->SetFocusedColumn(
				m_pReportControl->GetNextFocusableColumn(
					m_pReportControl->GetFocusedRow(),
					bBack ? m_pReportControl->m_pColumns->GetCount() : -1,
					bBack ? -1 : +1)
				);
		}
	}
}

void CXTPReportNavigator::MoveLeft(BOOL bSelectBlock, BOOL bIgnoreSelection)
{
	MoveLeftRight(TRUE, bSelectBlock, bIgnoreSelection);
}

void CXTPReportNavigator::MoveRight(BOOL bSelectBlock, BOOL bIgnoreSelection)
{
	MoveLeftRight(FALSE, bSelectBlock, bIgnoreSelection);
}

void CXTPReportNavigator::MoveFirstColumn()
{
	if  (!m_pReportControl)
		return;

	CXTPReportControl::CUpdateContext updateContext(m_pReportControl);
	CXTPReportRow* pFocusedRow = m_pReportControl->GetFocusedRow();
	CXTPReportColumn* pFocusedColumn = m_pReportControl->GetNextFocusableColumn(pFocusedRow, -1, +1);
	if (pFocusedColumn)
	{
		m_pReportControl->SetFocusedColumn(pFocusedColumn);
	}
}

void CXTPReportNavigator::MoveLastColumn()
{
	if  (!m_pReportControl)
		return;

	CXTPReportControl::CUpdateContext updateContext(m_pReportControl);
	CXTPReportRow* pFocusedRow = m_pReportControl->GetFocusedRow();
	CXTPReportColumn* pFocusedColumn = m_pReportControl->GetNextFocusableColumn(pFocusedRow, m_pReportControl->GetColumns()->GetCount(), -1);
	if (pFocusedColumn)
	{
		m_pReportControl->SetFocusedColumn(pFocusedColumn);
	}
}

void CXTPReportNavigator::MoveToColumn(int nColumnIndex, BOOL bClearIfNonFocusable)
{
	if (!m_pReportControl)
	{
		return;
	}

	nColumnIndex = max(0, nColumnIndex);
	nColumnIndex = min(nColumnIndex, m_pReportControl->GetColumns()->GetCount()-1);
	if (nColumnIndex < 0)
	{
		return;
	}

	CXTPReportControl::CUpdateContext updateContext(m_pReportControl);

	CXTPReportRow* pFocusedRow = m_pReportControl->GetFocusedRow();
	CXTPReportColumn* pColumn = m_pReportControl->GetColumns()->GetAt(nColumnIndex);
	if (!pColumn)
	{
		return;
	}

	CXTPReportRecordItem* pItem = pFocusedRow->GetRecord()->GetItem(pColumn);

	if (!pItem || !pItem->IsFocusable())
	{
		if (bClearIfNonFocusable)
		{
			pColumn = NULL;
		}
		else
		{
			return;
		}
	}

	m_pReportControl->SetFocusedColumn(pColumn);
}

void CXTPReportNavigator::SetCurrentFocusInHeadersRows(BOOL bCurrentFocusInHeadersRows)
{
	if(m_pReportControl->m_bHeaderRecordsVisible && m_pReportControl->m_bHeaderRowsAllowAccess)
	{
		m_bCurrentFocusInHeadersRows = bCurrentFocusInHeadersRows;
	}
	else
	{
		m_bCurrentFocusInHeadersRows = FALSE;
	}


	if (m_bCurrentFocusInHeadersRows)
	{
		MoveFirstVisibleRow(xtpRowTypeHeader);
	}
	else if (!m_bCurrentFocusInFootersRows && m_pReportControl->m_bHeaderRowsAllowAccess)
	{
		MoveFirstVisibleRow(xtpRowTypeBody);    // neither header nor footer is active
	}
}

void CXTPReportNavigator::SetCurrentFocusInFootersRows(BOOL bCurrentFocusInFootersRows)
{
	if(m_pReportControl->m_bFooterRecordsVisible && m_pReportControl->m_bFooterRowsAllowAccess)
	{
		m_bCurrentFocusInFootersRows = bCurrentFocusInFootersRows;
	}
	else
	{
		m_bCurrentFocusInFootersRows = FALSE;
	}

	if (m_bCurrentFocusInFootersRows)
	{
		MoveFirstVisibleRow(xtpRowTypeFooter);
	}
	else if (!m_bCurrentFocusInHeadersRows && m_pReportControl->m_bFooterRowsAllowAccess)
	{
		MoveFirstVisibleRow(xtpRowTypeBody);    // neither header nor footer is active
	}
}

BOOL CXTPReportNavigator::GetCurrentFocusInHeadersRows()
{
	return m_bCurrentFocusInHeadersRows;
}

BOOL CXTPReportNavigator::GetCurrentFocusInFootersRows()
{
	return m_bCurrentFocusInFootersRows;
}

void CXTPReportNavigator::SetMovePosition(XTPReportRowType RowType)
{
	switch(RowType)
	{
		case xtpRowTypeBody:    m_bCurrentFocusInHeadersRows = FALSE;   m_bCurrentFocusInFootersRows = FALSE; break;
		case xtpRowTypeHeader:  m_bCurrentFocusInHeadersRows = TRUE;    m_bCurrentFocusInFootersRows = FALSE; break;
		case xtpRowTypeFooter:  m_bCurrentFocusInHeadersRows = FALSE;   m_bCurrentFocusInFootersRows = TRUE; break;
	}
}

void CXTPReportNavigator::MoveFirstVisibleRow(XTPReportRowType TargetType)
{
	switch(TargetType)
	{
		case xtpRowTypeBody:    m_pReportControl->SetFocusedRow(m_pReportControl->m_pRows->GetAt(m_pReportControl->m_nTopRow));

								break;

		case xtpRowTypeHeader:  if (m_pReportControl->m_pHeaderRows)
								{
									if (m_pReportControl->m_pHeaderRows->GetCount()>0)
										m_pReportControl->SetFocusedRow(m_pReportControl->m_pHeaderRows->GetAt(0));
								}
								break;

		case xtpRowTypeFooter:  if (m_pReportControl->m_pFooterRows)
								{
									if (m_pReportControl->m_pFooterRows->GetCount()>0)
										m_pReportControl->SetFocusedRow(m_pReportControl->m_pFooterRows->GetAt(0));
								}
								break;
	}
}

void CXTPReportNavigator::MoveLastVisibleRow(XTPReportRowType TargetType)
{
	switch(TargetType)
	{
		case xtpRowTypeBody:    {
									int nRows = m_pReportControl->GetReportAreaRows(m_pReportControl->m_nTopRow, TRUE);

									if (nRows > -1 && m_pReportControl->m_pRows->GetCount()>0)
									{
										int nIdx = min(m_pReportControl->m_nTopRow + nRows, m_pReportControl->m_pRows->GetCount()-1);

										m_pReportControl->SetFocusedRow(m_pReportControl->m_pRows->GetAt(nIdx));
									}
								}
								break;

		case xtpRowTypeHeader:  if (m_pReportControl->m_pHeaderRows && m_pReportControl->m_pHeaderRows->GetCount()>0)
								{
									m_pReportControl->SetFocusedRow(
										m_pReportControl->m_pHeaderRows->GetAt(m_pReportControl->m_pHeaderRows->GetCount()-1));

								}
								break;

		case xtpRowTypeFooter:  if (m_pReportControl->m_pFooterRows && m_pReportControl->m_pFooterRows->GetCount()>0)
								{
									m_pReportControl->SetFocusedRow(
										m_pReportControl->m_pFooterRows->GetAt(m_pReportControl->m_pFooterRows->GetCount()-1));
								}
								break;
	}
}

