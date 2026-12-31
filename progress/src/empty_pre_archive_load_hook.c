/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
/**
 * Empty hook called immediately before an archive entry is loaded or unpacked by
 * load_texture_bank_into_entry, load_object_into_holder, load_model_from_archive and
 * load_level_script_asset. Callers pass an archive pointer and entry id (e.g. load_level_script_asset
 * passes (archive, assetId)), but this build ignores them and does nothing, so the loads proceed
 * exactly as if the call were absent; it is likely a placeholder for removed pre-load work.
 */
void empty_pre_archive_load_hook(void) {

}
