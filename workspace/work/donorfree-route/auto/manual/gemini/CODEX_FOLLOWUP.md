# AutoRecover follow-up

All four near-misses from the previous handoff now have exact local checks under their native C++ symbols. The checks require every original relocation offset to be represented in the object and compare the function bytes with relocations masked. All four symbols are externally defined, and the checker reported no data errors.

| Target | Native symbol | Output | Evidence |
| --- | --- | --- | --- |
| `0049d480` | `RBX::Network::Players::createLocalPlayer` | `exact 418/418` | Fresh MSVC 2008 compile of the current [NetworkPlayers.cpp](../../../../../rebuild/2008-06/native-classes/NetworkPlayers.cpp). [Result](codex_players_current_u9mhpz4v/proof.json). |
| `0053fa50` | `RBX::RenderBase::AggregatingSceneManager::setSleeping` | `exact 429/429` | Fresh MSVC 2008 compile of the current [SceneManagerAggregating2008.cpp](../../../../../rebuild/2008-06/native-classes/SceneManagerAggregating2008.cpp). [Result](codex_render_current_szdaesn0/proof.json). |
| `0057ad70` | `RBX::DataModel::~DataModel` | `exact 674/674` | Rechecked the existing native provider object. The current [DataModelRecovery_00578ef0.cpp](../../../../../rebuild/2008-06/native-classes/DataModelRecovery_00578ef0.cpp) SHA-256 matches its receipt. [Provider result](codex_datamodel_cached__ardvjzs/current_provider_receipt.json). An independent fresh compile of the cached destructor analog also matched after removing its duplicate, identical `IDataState` declaration. [Diagnostic result](codex_datamodel_cached__ardvjzs/proof.json). |
| `005d8540` | `RBX::Instance::visitDescendents` with the original Boost.Bind type | `exact 327/327` | Fresh MSVC 2008 compile of the [explicit instantiation](visit_descendents_005d8540.cpp) against the shared native header. [Result](codex_followup_005d8540_dwnazlpl/proof.json). |

The fresh RenderBase object also matched `00540240` (`AggregatingSceneManager::invalidateModel`) at 189/189 bytes. This identifies a native provider for the previous file-local member result.

These checks select the actual decorated C++ symbols. The address-named AutoRecover workflow still needs a reviewed symbol-map update to recognize them. The lease server remained unreachable in this session, so the shared AutoRecover drafts and owner ledger were preserved. The parked targets from the original prompt remain parked. The checks did not exercise provider selection or runtime behavior.
