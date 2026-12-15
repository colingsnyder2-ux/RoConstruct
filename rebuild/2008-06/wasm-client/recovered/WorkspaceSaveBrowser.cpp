// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/writer-2008
// File > Save for the browser host. The 2008 place writers are CWorkspace::SaveToFile (CWorkspaceSave.cpp:
// writeXmlModel = SerializerV2::newRootElement + DataModel::writeChildren, then CWorkspace::write =
// TextXmlWriterWithEmbeddedContent(contentProvider, stream).serialize) and DataModel::save 00579c10 (the same
// three steps into a stringstream, then an Http post). CWorkspace is an ATL COM object and DataModel::save posts
// to a URL, so neither runs in the page; this is their shared body writing into a string that the page downloads
// as .rbxl. The writer-2008 header carries the 2008 TextXmlWriterWithEmbeddedContent(ContentProvider*, ostream&).
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "util/ContentProvider.h"
#include "v8xml/XmlSerializer.h"
#include "v8xml/SerializerV2.h"
#include <boost/scoped_ptr.hpp>
#include <sstream>
#include <string>

std::string browserWritePlace(RBX::DataModel* dataModel)
{
    std::stringstream stream;
    {
        RBX::DataModel::Lock lock(dataModel);
        boost::scoped_ptr<XmlElement> root(SerializerV2::newRootElement());
        dataModel->writeChildren(root.get());
        TextXmlWriterWithEmbeddedContent machine(dataModel ? dataModel->getContentProvider() : 0, stream);
        machine.serialize(root.get());
        stream.flush();
    }
    return stream.str();
}

// Studio Copy / Cut (CRobloxDoc copy command): the selected instances written as a model document (the same
// newRootElement + Instance::write + writer steps), which rbx_insert_model reads back for Paste.
std::string browserWriteSelection(RBX::DataModel* dataModel)
{
    std::stringstream stream;
    {
        RBX::DataModel::Lock lock(dataModel);
        RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(static_cast<const RBX::ServiceProvider*>(dataModel));
        if (selection->begin() == selection->end()) return std::string();
        boost::scoped_ptr<XmlElement> root(SerializerV2::newRootElement());
        for (std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator it = selection->begin(); it != selection->end(); ++it)
            root->addChild((*it)->write());
        TextXmlWriterWithEmbeddedContent machine(dataModel->getContentProvider(), stream);
        machine.serialize(root.get());
        stream.flush();
    }
    return stream.str();
}
