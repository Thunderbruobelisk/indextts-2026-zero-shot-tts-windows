<p align="center"><img src="screenshots/logo.png" alt="IndexTTS 2026 logo" width="96"></p>
<h1 align="center">IndexTTS 2026</h1>
<p align="center">Open-source zero-shot text-to-speech from bilibili that clones a voice from one short clip, with emotion, speed and pronunciation control and a local Gradio WebUI</p>
<p align="center"><b>IndexTTS 2026 2.5.0 — free download for Windows 10 and Windows 11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-Bilibili--Model--Use--License-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-2.5.0-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cv/download_indextts-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

IndexTTS is bilibili's open-source text-to-speech project at github.com/index-tts/index-tts. On 31 December 2026 the repository showed 25,772 stars, 2,989 forks and 429 open issues, was created on 6 February 2025, and the API reported the last push on 29 September 2026. The head commit on main is d9e41aac from 29 September 2026, titled fix: fade at the end to avoid clicks when the stop token is sampled early (#806). Release v2.5.0 was published on 13 August 2026, after v2.0.0 in the same day and v1.5.0 in September 2025.

IndexTTS-2.5 is a 0.8B parameter model that clones a voice from a single reference clip and then reads new text in that voice. It covers Chinese, English, Japanese, Spanish and Arabic, and the paper is arXiv 2601.03888. Emotion comes from three sources: a second emotional reference audio, an eight number emotion vector (happy, angry, sad, afraid, disgusted, melancholic, surprised, calm), or an emotion description in text, each with an emo_alpha weight. Speaking speed is set with duration_factor between 0.5 and 2.0. Pronunciation can be pinned with Pinyin, English CMU phonemes and Japanese Kana, for example <行|XING2> or <minute|M IH1 . N AH0 T>.

There is no ready-made Windows installer from the project: it installs from git with the uv package manager, Python 3.10 or 3.11, and an NVIDIA GPU. The one command uv sync --all-extras brings in the Gradio 5.45.0 WebUI, DeepSpeed 0.17.1 and the flash-attn acceleration extra, and the models are pulled from Hugging Face or ModelScope with hf download IndexTeam/IndexTTS-2.5 --local-dir=checkpoints. uv run webui.py then serves a Gradio window at http://127.0.0.1:7860. This page is an independent reference for the Windows setup; the button above leads to our own download page.

## Screenshots

![IndexTTS-2.5 official demo space on Hugging Face with the Speech Synthesis tab: voice reference drop box, text field, language selector set to ZH, duration factor slider and the synthesis result panel](screenshots/indextts-2026-2.png)

![IndexTTS-2 official demo space with the experimental emotion controls expanded: emotion control method radios, the examples table with voice reference, emotion weight and emotion description columns](screenshots/indextts-2026-1.png)

<p align="center">
  <a href="https://software-expert.cv/download_indextts-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **Zero-shot voice cloning from one clip:** A single reference audio file defines the voice and the model reads any new text in it. The Python API takes spk_audio_prompt and text, and the WebUI has a Drop Audio Here box for the same file. No fine-tuning and no training run is involved.
- **IndexTTS-2.5 with five languages:** The 2026 release covers Chinese, English, Japanese, Spanish and Arabic, with cross-lingual cloning from a Chinese prompt. Every call takes a lang argument such as ZH or EN, and mixed-language text works in one synthesis pass.
- **Three ways to set the emotion:** Emotion can come from a reference audio clip, from an eight value vector in the order happy, angry, sad, afraid, disgusted, melancholic, surprised, calm, or from a text description via use_emo_text and emo_text. The emo_alpha value from 0.0 to 1.0 scales how much the emotion reference changes the output.
- **Speaking speed control:** duration_factor stretches or compresses the take: 1.2 makes the speech slower, 0.8 makes it faster, the valid range is 0.5 to 2.0 and the default is 1.0. It was added in the 2.5 release and works through both the WebUI and the Python API.
- **Pinyin, CMU phonemes and Japanese Kana:** Pronunciation is pinned inline with a pipe syntax, so a polyphonic character or a homograph is read the way you want. IndexTTS-2.5 adds CMU phonemes for English and Kana for Japanese on top of the Pinyin support that started in 2.0, and checkpoints/pinyin.vocab lists the valid Chinese syllables.
- **Local Gradio WebUI:** uv run webui.py starts a browser interface on http://127.0.0.1:7860 with speech synthesis tabs for the voice reference, text, language, duration factor, synthesis result and the experimental emotion controls. uv run webui.py --version 2 --model_dir ./checkpoints_2 switches the window to the older IndexTTS-2 weights and uv run webui.py -h lists every flag.
- **0.8B model, 0.21 RTF on an RTX 4090:** The project published RTF numbers, wall clock time divided by generated audio duration, measured on an RTX 4090 with kv_cache on. IndexTTS-2.5 lands at 0.2065 overall in BF16 and 0.2060 in FP32, against 0.3257 for IndexTTS-2 in FP16, so 2.5 is roughly a third faster on the same card.
- **Benchmarked on CV3-Eval:** The README carries two evaluation tables. On the zero-shot CV3-Eval set the RL variant of IndexTTS2.5 posts an average WER of 6.00 and speaker similarity of 73.63 at 0.8B parameters, and on cross-lingual transfer from Chinese it averages WER 6.17 and SS 70.20.
- **Python API and script entry points:** indextts.infer_v2_5.IndexTTS2 is the class for 2.5, with infer(spk_audio_prompt, text, lang, emo_audio_prompt, emo_vector, emo_text, emo_alpha, duration_factor, use_random, output_path). Two console entry points are installed: indextts and indextts2. The legacy 1.5 model is still importable from indextts.infer.
- **vLLM serving for production:** The project publishes a vLLM recipe at recipes.vllm.ai/IndexTeam/IndexTTS-2.5 for teams that want to serve the model behind an API instead of a browser window. A GPU diagnostic script, uv run tools/gpu_check.py, prints the cards it detects before you commit to an install.
- **bilibili Model Use License:** Code and weights ship under the bilibili Model Use License Agreement. Use is free, including commercial use, unless your company had more than 100 million monthly active users or more than RMB 1 billion revenue in the previous year, in which case bilibili must grant a separate written license. Copies must keep the copyright notices and this agreement, and high-risk deployments such as medical, military or biometric surveillance are out of scope.

## What's new in 2.5.0

- **Zero-shot voice cloning from one clip**
- **IndexTTS-2.5 with five languages**
- **Three ways to set the emotion**
- **Speaking speed control**

## How to install

1. Install git, then clone the repository: git clone https://github.com/index-tts/index-tts.git and cd index-tts.
2. Install uv with pip install -U uv and run uv sync --all-extras. If DeepSpeed causes trouble on Windows, drop --all-extras and add the extras you want by hand, for example --extra webui. On a slow connection pass --default-index with the aliyun or tuna PyPI mirror.
3. Pull the weights with uv tool install huggingface-hub and hf download IndexTeam/IndexTTS-2.5 --local-dir=checkpoints, or use the ModelScope equivalent modelscope download --model IndexTeam/IndexTTS-2.5 --local_dir checkpoints. IndexTTS-2 lives in its own folder, checkpoints_2.
4. Run uv run tools/gpu_check.py to confirm that CUDA and the GPU are visible. A CUDA error during the install means your NVIDIA driver or toolkit is older than 12.8.
5. Start the interface with uv run webui.py and open http://127.0.0.1:7860. Use uv run webui.py --version 2 --model_dir ./checkpoints_2 to bring up the IndexTTS-2 weights instead.
6. In the Speech Synthesis tab drop a reference clip, type the text, pick the language and press Synthesize. The first start fetches the example audio clips from Hugging Face or ModelScope, so the folder examples gets populated then.
7. Open Settings to switch BF16 for 2.5 or FP16 for 2.0, which lowers VRAM, turn DeepSpeed on or off, and enable the compiled CUDA kernels. The README notes DeepSpeed helps on some hardware and hurts on others, so try both.
8. For emotion, set the emotion control method to an emotion reference audio or an emotion vector, then tune the weight. For scripted runs call tts.infer(...) from Python with spk_audio_prompt, text, lang and any of emo_audio_prompt, emo_vector, emo_text, emo_alpha and duration_factor.
9. For batch or server work use the CLI entry point or the vLLM recipe, and keep the license terms and the DISCLAIMER file in mind before you ship generated speech.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit, or Linux. The README calls out Windows only for DeepSpeed, which may be hard to install there, and for 4090 speed numbers | Windows 11 x64 with an NVIDIA GPU |
| Python | pyproject.toml declares requires-python >=3.10,<3.12. uv creates the 3.10 or 3.11 environment for you when you run uv sync | Python 3.11, managed by uv |
| Package manager | uv is required for a reliable install: pip install -U uv, then uv sync --all-extras. The webui extra adds gradio 5.45.0, deepspeed adds deepspeed 0.17.1, accel adds flash-attn, which also needs triton on Windows | uv sync --all-extras on a CUDA 12.8 machine |
| GPU | NVIDIA GPU with CUDA. The lock file pins PyTorch built for NVIDIA Toolkit 12.8, and a CUDA error during install means the driver or toolkit is older. BF16 is used for 2.5 and FP16 for 2.0 to cut VRAM; the Python API can fall back to CPU with use_cuda_kernel and use_deepspeed off, but it is slow | RTX 4090 class card for the published RTF numbers |
| Memory | The 0.8B model runs on a recent 8 GB card in BF16; DeepSpeed and CUDA kernels are optional speed ups, and the README says DeepSpeed may be slower on some hardware | BF16 inference on a card with at least 8 GB VRAM |
| Disk Space | Model weights download to checkpoints; IndexTTS-2 keeps a second set in checkpoints_2, and the example audio clips are fetched on the first WebUI start | Room for both checkpoint folders plus the torch and flash-attn wheels |
| Internet | Needed for git clone, uv sync, and the Hugging Face or ModelScope model download. Mirror flags exist for slow networks in China, and HF_ENDPOINT can point at hf-mirror.com | Connection during install and the first model pull |
| Audio input | One short reference clip per voice, WAV or MP3, plus an optional second clip for emotion. A microphone is not required | A clean 5 to 15 second reference recording |

## Compatibility

- Windows 10 and Windows 11 x64, and Linux; DeepSpeed is optional and may need to be skipped on Windows
- Python 3.10 or 3.11, uv manages the environment; dependency lock resolves PyTorch against CUDA 12.8
- Extras: webui (gradio 5.45.0), deepspeed (0.17.1), accel (flash-attn, needs triton on Windows)
- Models: IndexTTS-2.5, IndexTTS-2 and the legacy IndexTTS-1.5, each with its own checkpoint folder
- Languages for 2.5: Chinese, English, Japanese, Spanish, Arabic; pronunciation control via Pinyin, CMU phonemes and Kana
- Inference: BF16 for 2.5 and FP16 for 2.0, optional DeepSpeed, optional compiled CUDA kernels, kv_cache on by default in the benchmarks
- Serving: local Gradio WebUI on port 7860, the Python API classes in indextts/infer_v2.py and infer_v2_5.py, and the published vLLM recipe
- License: bilibili Model Use License Agreement, with a separate written license required above 100 million monthly active users or RMB 1 billion annual revenue
- Source: github.com/index-tts/index-tts, 25,772 stars, 2,989 forks, 429 open issues, created 6 February 2025, last push 29 September 2026, not archived
- Release v2.5.0 published 13 August 2026; paper arXiv 2601.03888

## FAQ

<details>
<summary>Is IndexTTS free?</summary>

The code and weights are free to use under the bilibili Model Use License Agreement, and commercial use is allowed. The exception is scale: if you or your affiliates had more than 100 million monthly active users in the previous month, or more than RMB 1 billion in revenue last year, you need a separate written license from bilibili. You must also keep the copyright notices and the agreement in every copy.

</details>

<details>
<summary>Can I use it on Windows without an NVIDIA GPU?</summary>

It will run on the CPU through the Python API, but it is slow enough that the WebUI workflow becomes painful. The install itself targets CUDA 12.8 and the published speed numbers come from an RTX 4090. If you have an AMD card or no dGPU, this is not the tool to start with.

</details>

<details>
<summary>Why do I get a CUDA error during installation?</summary>

The lock file pins PyTorch built for CUDA Toolkit 12.8. Update the NVIDIA driver and install the CUDA 12.8 toolkit, then rerun uv sync. A CUDA error at install time is the README's own signal that the machine is behind.

</details>

<details>
<summary>DeepSpeed fails to build on Windows. What now?</summary>

Skip it. Install with uv sync --extra webui instead of --all-extras, or add the extras you want one by one. The README also warns that DeepSpeed can make inference slower depending on hardware, drivers and OS, so it is not required for a working setup.

</details>

<details>
<summary>How much reference audio do I need?</summary>

One short clip is enough for the voice. The example files in the repository are a few seconds long, and the README describes a clean mono recording as the input. For emotion you can add a second clip, or use the emotion vector, or describe the emotion in text instead.

</details>

<details>
<summary>What is the emotion vector order?</summary>

Eight floats in the order happy, angry, sad, afraid, disgusted, melancholic, surprised, calm, each between 0 and 1. For example [0, 0, 0.8, 0, 0, 0, 0, 0] gives a sad reading. Setting use_random to True varies the delivery, but the README notes it lowers cloning fidelity.

</details>

<details>
<summary>Why does use_emo_text fail with a RuntimeError on 2.5?</summary>

IndexTTS-2.5 needs the Qwen emotion model loaded for that path. Construct the class with use_qwen_emo=True, for example IndexTTS2(cfg_path=..., model_dir=..., use_qwen_emo=True). IndexTTS-2 does not need the flag.

</details>

<details>
<summary>How do I fix a mispronounced character or word?</summary>

Use the inline pipe notation. In Chinese write <行|XING2> or <行|HANG2>, in English write <minute|M IH1 . N AH0 T>, in Japanese write <上手|じょうず>. The valid Pinyin syllables are listed in checkpoints/pinyin.vocab; the English phones follow the CMU dictionary.

</details>

<details>
<summary>How do I make the speech slower or faster?</summary>

Pass duration_factor to infer or use the control in the WebUI. Values above 1.0 slow the speech down, values below 1.0 speed it up, the range is 0.5 to 2.0 and the default is 1.0. It is a 2.5 feature and needs the 2.5 checkpoint folder.

</details>

<details>
<summary>Which model folder do I use for which version?</summary>

IndexTTS-2.5 expects checkpoints with config.yaml and pinyin.vocab from IndexTeam/IndexTTS-2.5. IndexTTS-2 expects checkpoints_2 and is started with uv run webui.py --version 2 --model_dir ./checkpoints_2. The legacy 1.5 model is imported from indextts.infer instead.

</details>

<details>
<summary>Does it need an internet connection to synthesize?</summary>

No, after the install and the first model download everything runs locally. The only online step is the one-time fetch of the example audio in the examples folder, which the WebUI does on first start.

</details>

<details>
<summary>Where do the screenshots come from?</summary>

Both are captures of the official demo spaces run by the IndexTeam: the first shows the IndexTTS-2.5 Speech Synthesis tab with the voice reference, text, language and duration factor fields, the second shows the IndexTTS-2 tab with the experimental emotion controls expanded and the example table.

</details>

<details>
<summary>Can I serve it for production instead of the browser UI?</summary>

Yes. The project publishes a vLLM recipe at recipes.vllm.ai/IndexTeam/IndexTTS-2.5, and the Python classes in indextts/infer_v2_5.py can be called from your own service. Remember that the license still applies to generated speech at any scale.

</details>

<details>
<summary>Where can I download IndexTTS 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the IndexTTS 2026 2.5.0 offline installer guide for Windows 10 and Windows 11 (x64) with system requirements, screenshots and FAQ. Keywords: indextts 2026 free download, indextts 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cv/download_indextts-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the Bilibili-Model-Use-License License. Copyright (c) 2026 bilibili.
