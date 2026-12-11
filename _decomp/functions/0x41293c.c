// rea decompile_all
// name: FUN_0041293c
// address: 0x41293c
// body: available
// range: 0x41293c-0x412afe inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41296e (push 0x412aff followed by fs-segment stack chaining); handler 0x412aff lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041293c(void)

{
  int iVar1;
  undefined1 *puVar2;
  DWORD DVar3;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined1 *puStack_188;
  undefined1 *puStack_184;
  undefined1 *puStack_180;
  undefined4 local_178;
  undefined4 local_174;
  undefined1 local_170;
  undefined4 local_16c;
  undefined1 local_168;
  undefined4 local_164;
  undefined1 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined1 local_14c;
  undefined4 local_148;
  undefined1 local_144;
  undefined4 local_140;
  undefined1 local_13c;
  undefined4 local_138;
  undefined1 local_134;
  CHAR local_12d [261];
  _MEMORY_BASIC_INFORMATION local_28;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_180 = local_12d + 0x129;
  local_178 = 0;
  local_154 = 0;
  local_15c = 0;
  local_158 = 0;
  local_8 = 0;
  puStack_184 = &LAB_00412aff;
  puStack_188 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_188;
  iVar1 = *(int *)(in_stack_00000004 + -4);
  if (*(int *)(iVar1 + 0x14) == 0) {
    puStack_180 = local_12d + 0x129;
    FUN_004077e0(PTR_PTR_00787774,&local_8);
  }
  else {
    FUN_004077e0(PTR_PTR_007870e4,&local_8);
  }
  local_c = *(undefined4 *)(iVar1 + 0x18);
  VirtualQuery(*(LPCVOID *)(iVar1 + 0xc),&local_28,0x1c);
  if (local_28.State == 0x1000) {
    DVar3 = GetModuleFileNameA(local_28.AllocationBase,local_12d,0x105);
    if (DVar3 != 0) {
      local_150 = *(undefined4 *)(iVar1 + 0xc);
      local_14c = 5;
      FUN_0040554c(&local_158,local_12d,0x105);
      FUN_0040db50(local_158,&local_154);
      local_148 = local_154;
      local_144 = 0xb;
      local_140 = local_8;
      local_13c = 0xb;
      local_138 = local_c;
      local_134 = 5;
      puVar5 = &local_150;
      uVar4 = 3;
      FUN_004077e0(PTR_PTR_00787330,&local_15c);
      FUN_0041251c(PTR_DAT_0040c110,1,local_15c,uVar4,puVar5);
      goto LAB_00412ace;
    }
  }
  local_174 = *(undefined4 *)(iVar1 + 0xc);
  local_170 = 5;
  local_16c = local_8;
  local_168 = 0xb;
  local_164 = local_c;
  local_160 = 5;
  puVar5 = &local_174;
  uVar4 = 2;
  FUN_004077e0(PTR_PTR_00787128,&local_178);
  FUN_0041251c(PTR_DAT_0040c110,1,local_178,uVar4,puVar5);
LAB_00412ace:
  puVar2 = puStack_188;
  *in_FS_OFFSET = uVar4;
  puStack_188 = &LAB_00412b06;
  FUN_004052dc(&local_178,uVar4,puVar2);
  FUN_00405300(&local_15c,3);
  FUN_004052dc(&local_8);
  return;
}

