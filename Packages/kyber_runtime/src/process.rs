use std::{collections::HashMap, env, fs::File, io::{Read, Seek, SeekFrom}, path::{Path, PathBuf}, process::{Child, Command}, sync::{Mutex, OnceLock}};
use anyhow::{bail, ensure, Context, Result};
use chrono::Datelike;

const EXPECTED_TIME_DATE_STAMP: u32 = 0x6B0D9AD5;
const EXPECTED_SIZE_OF_IMAGE: u32 = 0x04977000;
const SETUP_README_URL: &str = "https://github.com/birdenly/Kyber-Outpost#how-to-play";

fn read_exact_at(file: &mut File, offset: u64, len: usize) -> Option<Vec<u8>> {
    file.seek(SeekFrom::Start(offset)).ok()?;
    let mut buf = vec![0u8; len];
    file.read_exact(&mut buf).ok()?;
    Some(buf)
}

fn validate_game_executable(path: &Path) -> Result<()> {
    let mut file = File::open(path).with_context(|| format!("Could not open {}", path.display()))?;
    let dos = read_exact_at(&mut file, 0, 0x40)
        .filter(|b| b[0] == b'M' && b[1] == b'Z')
        .ok_or_else(|| anyhow::anyhow!(
            "Unsupported game executable: {}. This build targets the updated Dec 2026 STAR WARS Battlefront II executable. Any other version will not work. See: {SETUP_README_URL}",
            path.display()
        ))?;
    let pe_off = u32::from_le_bytes(dos[0x3C..0x40].try_into().unwrap()) as u64;
    let pe = read_exact_at(&mut file, pe_off, 24)
        .filter(|b| &b[0..4] == b"PE\0\0")
        .ok_or_else(|| anyhow::anyhow!(
            "Unsupported game executable: {}. See: {SETUP_README_URL}",
            path.display()
        ))?;
    let num_sections = u16::from_le_bytes(pe[6..8].try_into().unwrap()) as usize;
    let timestamp = u32::from_le_bytes(pe[8..12].try_into().unwrap());
    let opt_size = u16::from_le_bytes(pe[20..22].try_into().unwrap()) as usize;
    if opt_size < 128 {
        bail!("Unsupported game executable: {}. See: {SETUP_README_URL}", path.display());
    }
    let opt_off = pe_off + 24;
    let opt = read_exact_at(&mut file, opt_off, opt_size)
        .filter(|b| u16::from_le_bytes(b[0..2].try_into().unwrap()) == 0x20B)
        .ok_or_else(|| anyhow::anyhow!("Unsupported game executable: {}. See: {SETUP_README_URL}", path.display()))?;
    let size_of_image = u32::from_le_bytes(opt[56..60].try_into().unwrap());
    if timestamp != EXPECTED_TIME_DATE_STAMP || size_of_image != EXPECTED_SIZE_OF_IMAGE {
        bail!(
            "Unsupported game version ({}). This build of Kyber Outpost targets the updated Dec 2026 STAR WARS Battlefront II executable. Any other version will not work. Follow the README: {SETUP_README_URL}",
            path.display()
        );
    }
    let import_rva = u32::from_le_bytes(opt[120..124].try_into().unwrap());
    let import_size = u32::from_le_bytes(opt[124..128].try_into().unwrap());
    let sec_bytes = read_exact_at(&mut file, opt_off + opt_size as u64, num_sections * 40).unwrap_or_default();
    let sections: Vec<(u32, u32, u32)> = sec_bytes.chunks_exact(40).map(|c| {
        let vsize = u32::from_le_bytes(c[8..12].try_into().unwrap());
        let vaddr = u32::from_le_bytes(c[12..16].try_into().unwrap());
        let rsize = u32::from_le_bytes(c[16..20].try_into().unwrap());
        let rptr = u32::from_le_bytes(c[20..24].try_into().unwrap());
        (vaddr, vsize.max(rsize), rptr)
    }).collect();
    let rva_to_off = |rva: u32| -> Option<u64> {
        sections.iter().find(|&&(va, span, _)| rva >= va && rva < va.saturating_add(span))
            .map(|&(va, _, rp)| (rp + (rva - va)) as u64)
    };
    let mut has_anadius = false;
    if import_rva != 0 && import_size >= 20 {
        if let Some(imp_off) = rva_to_off(import_rva) {
            let count = ((import_size / 20) as usize).clamp(1, 512);
            if let Some(table) = read_exact_at(&mut file, imp_off, count * 20) {
                for entry in table.chunks_exact(20) {
                    let oft = u32::from_le_bytes(entry[0..4].try_into().unwrap());
                    let name_rva = u32::from_le_bytes(entry[12..16].try_into().unwrap());
                    let ft = u32::from_le_bytes(entry[16..20].try_into().unwrap());
                    if oft == 0 && name_rva == 0 && ft == 0 { break; }
                    if let Some(name_off) = rva_to_off(name_rva) {
                        if let Some(name_buf) = read_exact_at(&mut file, name_off, 32) {
                            let end = name_buf.iter().position(|&b| b == 0).unwrap_or(name_buf.len());
                            let name = String::from_utf8_lossy(&name_buf[..end]).to_ascii_lowercase();
                            if name == "anadius64" || name == "anadius64.dll" {
                                has_anadius = true;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if !has_anadius {
        bail!(
            "STAR WARS Battlefront II has not been unwrapped yet ({}). Run setup_outpost.bat in your game folder before launching. Follow the README: {SETUP_README_URL}",
            path.display()
        );
    }
    Ok(())
}

static GAMES: OnceLock<Mutex<HashMap<u32, Child>>> = OnceLock::new();

fn games() -> &'static Mutex<HashMap<u32, Child>> {
    GAMES.get_or_init(|| Mutex::new(HashMap::new()))
}

fn track(mut command: Command) -> Result<u32> {
    let child = command.spawn().context("Could not start the local game process")?;
    let pid = child.id();
    games().lock().unwrap().insert(pid, child);
    Ok(pid)
}

pub fn start_game(slug: &str, path_override: Option<&str>, arguments: Vec<String>) -> Result<u32> {
    ensure!(cfg!(windows), "The local game runtime currently supports Windows only");
    let path = super::discovery::find_game(slug, path_override)?;
    validate_game_executable(&path)?;
    let module = env::var_os("KYBER_MODULE_PATH").map(PathBuf::from)
        .or_else(|| env::current_exe().ok().map(|path| path.with_file_name("Kyber.dll")))
        .context("Could not locate the bundled Kyber.dll")?;
    let profile = super::local_profile();
    super::configuration::prepare(&path, &module, &profile)?;
    let today = chrono::Utc::now();
    let time = (104729 * today.year() as u32) ^ (224737 * today.month()) ^ (350377 * today.day());
    let handshake = time ^ (time << 16) ^ (time >> 16);
    let mut command = Command::new(&path);
    command.args(arguments).current_dir(path.parent().unwrap())
        .env("EAAuthCode", "unavailable")
        .env("EAEgsProxyIpcPort", "0")
        .env("EAEntitlementSource", "EA")
        .env("EAExternalSource", "EA")
        .env("EAFreeTrialGame", "false")
        .env("EAGameLocale", "en_US")
        .env("EAGenericAuthToken", "")
        .env("EALaunchCode", "unavailable")
        .env("EALaunchOwner", "EA")
        .env("EALaunchEAID", &profile.name)
        .env("EALaunchEnv", "production")
        .env("EALaunchOfflineMode", "true")
        .env("EALaunchUserAuthToken", "lan_offline_token")
        .env("EAAccessTokenJWS", "lan_offline_token")
        .env("EASecureLaunchTokenTemp", &profile.id)
        .env("EARtPLaunchCode", handshake.to_string())
        .env("EASteamProxyIpcPort", "0")
        .env("ContentId", super::CONTENT_ID)
        .env("EAConnectionId", super::CONTENT_ID)
        .env("EALicenseToken", super::CONTENT_ID)
        .env("EAOnErrorExitRetCode", "1")
        // The offline emulator owns the SDK integration; there is no LSX server.
        .env_remove("EALsxPort").env_remove("MXLaunchId");
    log::info!("Starting local Battlefront II: {}", path.display());
    track(command)
}

pub fn is_running(pid: u32) -> Result<bool> {
    let mut tracked = games().lock().unwrap();
    match tracked.get_mut(&pid) {
        Some(child) => Ok(child.try_wait()?.is_none()),
        None => Ok(false),
    }
}

pub fn forget_finished(pid: u32) -> Result<()> {
    let mut tracked = games().lock().unwrap();
    if let Some(child) = tracked.get_mut(&pid) {
        ensure!(child.try_wait()?.is_some(), "The game is still running");
    }
    tracked.remove(&pid);
    Ok(())
}

pub fn stop_game(pid: u32) -> Result<()> {
    let mut tracked = games().lock().unwrap();
    if let Some(mut child) = tracked.remove(&pid) {
        if child.try_wait()?.is_none() { child.kill()?; }
        child.wait()?;
    }
    Ok(())
}

#[cfg(windows)]
pub fn module_loaded(pid: u32, expected: &Path) -> Result<bool> {
    use std::mem;
    use winapi::um::{handleapi::{CloseHandle, INVALID_HANDLE_VALUE}, tlhelp32::{CreateToolhelp32Snapshot, Module32FirstW, Module32NextW, MODULEENTRY32W, TH32CS_SNAPMODULE, TH32CS_SNAPMODULE32}};
    unsafe {
        let snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
        if snapshot == INVALID_HANDLE_VALUE { return Ok(false); }
        struct Snapshot(winapi::um::winnt::HANDLE);
        impl Drop for Snapshot { fn drop(&mut self) { unsafe { CloseHandle(self.0); } } }
        let _guard = Snapshot(snapshot);
        let mut entry: MODULEENTRY32W = mem::zeroed();
        entry.dwSize = mem::size_of::<MODULEENTRY32W>() as u32;
        let expected = expected.to_string_lossy().replace('/', "\\").to_lowercase();
        let mut found = Module32FirstW(snapshot, &mut entry);
        while found != 0 {
            let length = entry.szExePath.iter().position(|c| *c == 0).unwrap_or(entry.szExePath.len());
            let path = String::from_utf16_lossy(&entry.szExePath[..length]).replace('/', "\\").to_lowercase();
            if path == expected { return Ok(true); }
            found = Module32NextW(snapshot, &mut entry);
        }
        Ok(false)
    }
}

#[cfg(not(windows))]
pub fn module_loaded(_pid: u32, _expected: &Path) -> Result<bool> {
    anyhow::bail!("Module verification currently supports Windows only")
}

#[cfg(all(test, windows))]
mod tests {
    use super::*;
    use std::{os::windows::process::CommandExt, time::{Duration, Instant}};
    #[test]
    fn direct_child_is_tracked_and_its_exit_is_observed_without_bootstrap() {
        let mut command = Command::new("cmd.exe");
        command.args(["/C", "exit", "23"]).creation_flags(0x08000000);
        let pid = track(command).unwrap();
        let deadline = Instant::now() + Duration::from_secs(5);
        while is_running(pid).unwrap() {
            assert!(Instant::now() < deadline);
            std::thread::sleep(Duration::from_millis(10));
        }
        assert_eq!(games().lock().unwrap().get_mut(&pid).unwrap().try_wait().unwrap().unwrap().code(), Some(23));
        forget_finished(pid).unwrap();
        assert!(!is_running(pid).unwrap());
    }
}
