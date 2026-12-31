#include <stdio.h>
#include <string>
#include <system/CFFI.h>
#include <ui/FileDialog.h>
#include <ui/Window.h>
#include <vector>

namespace lime
{

	struct FileDialogData
	{
		AutoGCRoot *callback;
		std::vector<SDL_DialogFileFilter> filters;
		bool save = false;
	};

	struct MainThreadCallbackData
	{
		const char **filelist;
		int filecount;
		int filter;
		FileDialogData *dialogData;
	};

	static void SDLCALL mainThreadCallback(void *userdata)
	{
		auto *mainData = static_cast<MainThreadCallbackData *>(userdata);

		if (mainData)
		{
			auto *data = mainData->dialogData;

			if (data)
			{
				if (data->callback)
				{
					value files;

					if (data->save)
					{
						files = mainData->filecount > 0 ? alloc_string(mainData->filelist[0]) : alloc_null();
					}
					else
					{
						files = alloc_array(mainData->filecount);

						for (int i = 0; i < mainData->filecount; ++i)
						{
							val_array_set_i(files, i, alloc_string(mainData->filelist[i]));
						}
					}

					val_call2(data->callback->get(), files, alloc_int(mainData->filter));

					delete data->callback;
				}

				for (auto &f : data->filters)
				{
					SDL_free((void *)f.name);
					SDL_free((void *)f.pattern);
				}

				if (mainData->filelist)
				{
					for (int i = 0; i < mainData->filecount; ++i)
					{
						SDL_free((void *)mainData->filelist[i]);
					}

					SDL_free((void *)mainData->filelist);
				}

				delete data;
			}

			delete mainData;
		}
	}

	static void SDLCALL dialogFileCallbackThunk(void *userdata, const char *const *filelist, int filter)
	{
		auto *data = static_cast<FileDialogData *>(userdata);

		if (data)
		{
			int filecount = 0;

			if (filelist && (*filelist))
			{
				while (filelist[filecount] != nullptr)
				{
					filecount++;
				}
			}

			auto *mainData = new MainThreadCallbackData;

			mainData->filecount = filecount;
			mainData->filter = filter;
			mainData->dialogData = data;

			if (filecount > 0 && filelist)
			{
				mainData->filelist = static_cast<const char **>(SDL_malloc((filecount + 1) * sizeof(const char *)));

				for (int i = 0; i < filecount; ++i)
				{
					mainData->filelist[i] = SDL_strdup(filelist[i]);
				}

				mainData->filelist[filecount] = nullptr;
			}
			else
			{
				mainData->filelist = nullptr;
			}

			SDL_RunOnMainThread(mainThreadCallback, mainData, false);
		}
	}

	static std::vector<SDL_DialogFileFilter> buildFilters(value names, value patterns, int count)
	{
		std::vector<SDL_DialogFileFilter> filters;

		if (!val_is_null(names) && !val_is_null(patterns))
		{
			filters.reserve(count);

			for (int i = 0; i < count; ++i)
			{
				SDL_DialogFileFilter f;
				f.name = SDL_strdup(val_string(val_array_i(names, i)));
				f.pattern = SDL_strdup(val_string(val_array_i(patterns, i)));
				filters.push_back(f);
			}
		}

		return filters;
	}

	void FileDialog::OpenDirectory(Window *window, value title, value callback, value defaultPath, bool allowMultiple)
	{
		SDL_PropertiesID props = SDL_CreateProperties();

		SDL_SetPointerProperty(props, SDL_PROP_FILE_DIALOG_WINDOW_POINTER, window ? window->sdlWindow : NULL);
		SDL_SetStringProperty(props, SDL_PROP_FILE_DIALOG_LOCATION_STRING, !val_is_null(defaultPath) ? val_string(defaultPath) : NULL);
		SDL_SetBooleanProperty(props, SDL_PROP_FILE_DIALOG_MANY_BOOLEAN, allowMultiple);
		SDL_SetStringProperty(props, SDL_PROP_FILE_DIALOG_TITLE_STRING, !val_is_null(title) ? val_string(title) : NULL);

		auto *dialogData = new FileDialogData;
		dialogData->callback = val_is_null(callback) ? nullptr : new AutoGCRoot(callback);
		SDL_ShowFileDialogWithProperties(SDL_FILEDIALOG_OPENFOLDER, dialogFileCallbackThunk, dialogData, props);

		SDL_DestroyProperties(props);
	}

	void FileDialog::OpenFile(Window *window, value title, value callback, value names, value patterns, int filterCount, value defaultPath, bool allowMultiple)
	{
		auto *dialogData = new FileDialogData;
		dialogData->callback = val_is_null(callback) ? nullptr : new AutoGCRoot(callback);
		dialogData->filters = buildFilters(names, patterns, filterCount);

		SDL_PropertiesID props = SDL_CreateProperties();

		SDL_SetPointerProperty(props, SDL_PROP_FILE_DIALOG_FILTERS_POINTER, (void *)dialogData->filters.data());
		SDL_SetNumberProperty(props, SDL_PROP_FILE_DIALOG_NFILTERS_NUMBER, static_cast<int>(dialogData->filters.size()));
		SDL_SetPointerProperty(props, SDL_PROP_FILE_DIALOG_WINDOW_POINTER, window ? window->sdlWindow : NULL);
		SDL_SetStringProperty(props, SDL_PROP_FILE_DIALOG_LOCATION_STRING, !val_is_null(defaultPath) ? val_string(defaultPath) : NULL);
		SDL_SetBooleanProperty(props, SDL_PROP_FILE_DIALOG_MANY_BOOLEAN, allowMultiple);
		SDL_SetStringProperty(props, SDL_PROP_FILE_DIALOG_TITLE_STRING, !val_is_null(title) ? val_string(title) : NULL);

		SDL_ShowFileDialogWithProperties(SDL_FILEDIALOG_OPENFILE, dialogFileCallbackThunk, dialogData, props);

		SDL_DestroyProperties(props);
	}

	void FileDialog::SaveFile(Window *window, value title, value callback, value names, value patterns, int filterCount, value defaultPath)
	{
		auto *dialogData = new FileDialogData;
		dialogData->callback = val_is_null(callback) ? nullptr : new AutoGCRoot(callback);
		dialogData->filters = buildFilters(names, patterns, filterCount);
		dialogData->save = true;

		SDL_PropertiesID props = SDL_CreateProperties();

		SDL_SetPointerProperty(props, SDL_PROP_FILE_DIALOG_FILTERS_POINTER, (void *)dialogData->filters.data());
		SDL_SetNumberProperty(props, SDL_PROP_FILE_DIALOG_NFILTERS_NUMBER, static_cast<int>(dialogData->filters.size()));
		SDL_SetPointerProperty(props, SDL_PROP_FILE_DIALOG_WINDOW_POINTER, window ? window->sdlWindow : NULL);
		SDL_SetStringProperty(props, SDL_PROP_FILE_DIALOG_LOCATION_STRING, !val_is_null(defaultPath) ? val_string(defaultPath) : NULL);
		SDL_SetStringProperty(props, SDL_PROP_FILE_DIALOG_TITLE_STRING, !val_is_null(title) ? val_string(title) : NULL);

		SDL_ShowFileDialogWithProperties(SDL_FILEDIALOG_SAVEFILE, dialogFileCallbackThunk, dialogData, props);

		SDL_DestroyProperties(props);
	}

} // namespace lime
